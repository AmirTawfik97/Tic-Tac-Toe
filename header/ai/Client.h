#pragma once

#include <string>
#include <optional>

#include "httplib.h"

namespace llmclient
{
    struct ClientConfig
    {
        std::string host{ "http://localhost:11434" };
        std::string endpoint{ "/v1/responses" };
        std::string modelName{ "llama3.2:3b" };
        httplib::Headers headers{};
        int connection_timeout{ 400 };
        int read_timeout{ 400 };
        int write_timeout{ 400 };
        int maxOutputTokens{ 20 }; // The output is just a number
    };

    class ModelClient
    {
    public:
        explicit ModelClient(ClientConfig clientConfig);

        std::string ask(const std::string& prompt,
            const std::optional<std::string>& instructions = std::nullopt,
            std::optional<int> maxOutputTokens = std::nullopt);

    private:
        std::string buildRequest(const std::string& prompt,
            const std::optional<std::string>& instructions,
            int max_output_tokens);

        std::string parseResponse(const std::string& body);

    private:
        ClientConfig config;
        httplib::Client client;
    };
} // namespace llmclient

using Client = llmclient::ModelClient;