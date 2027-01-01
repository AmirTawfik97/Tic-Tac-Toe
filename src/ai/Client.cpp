#include <format>

#include "Client.h"
#include "nlohmann/json.hpp"

using JSON = nlohmann::json;

namespace llmclient
{
    ModelClient::ModelClient(ClientConfig clientConfig)
        : config{ clientConfig }, client(config.host)
    {
        client.set_connection_timeout(config.connection_timeout);
        client.set_read_timeout(config.read_timeout);
        client.set_write_timeout(config.write_timeout);
    }


    std::string ModelClient::ask(const std::string& prompt,
        const std::optional<std::string>& instructions,
        std::optional<int> maxOutputTokens)
    {
        int tokens = maxOutputTokens.value_or(config.maxOutputTokens);

        std::string requestBody = buildRequest(prompt, instructions, tokens);

        //auto response = client.Post(config.endpoint, requestBody, "application/json");
        auto response = client.Post(config.endpoint, config.headers, requestBody, "application/json");

        if (!response)
            throw std::runtime_error("HTTP request failed: " + httplib::to_string(response.error()));

        if (response->status != 200)
            throw std::runtime_error(std::format("HTTP error {}: {}", response->status, response->body));

        return parseResponse(response->body);
    }

    std::string ModelClient::buildRequest(const std::string& prompt,
        const std::optional<std::string>& instructions,
        int maxOutputTokens)
    {
        JSON request;
        request["model"] = config.modelName;
        request["input"] = prompt;
        request["max_output_tokens"] = maxOutputTokens;

        if (instructions.has_value())
            request["instructions"] = instructions.value();

        return request.dump();
    }

    std::string ModelClient::parseResponse(const std::string& body)
    {
        JSON response = JSON::parse(body);

        const std::string status = response.at("status").get<std::string>();
        if (status == "failed")
        {
            const std::string error_code = response.at("error").at("code").get<std::string>();
            const std::string error_message = response.at("error").at("message").get<std::string>();
            throw std::runtime_error(
                std::format("API Error {}: {}", error_code, error_message)
            );
        }

        if (status != "completed")
            throw std::runtime_error(std::format("Unexpected status: {}", status));

        std::string complete_text;
        const auto& output_array = response.at("output");
        for (const auto& item : output_array) {
            if (item.at("type").get<std::string>() == "message") {
                const auto& content_array = item.at("content");
                for (const auto& content_item : content_array) {
                    if (content_item.at("type").get<std::string>() == "output_text") {
                        complete_text += content_item.at("text").get<std::string>();
                    }
                }
            }
        }

        if (complete_text.empty()) {
            throw std::runtime_error("No output_text found in response");
        }

        return complete_text;

    }
}