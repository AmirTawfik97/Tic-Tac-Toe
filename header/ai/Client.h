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
        std::string modelName{"llama3.2:3b"};
        int connection_timeout{ 30 };
        int read_timeout {30};
        int write_timeout{30};
        int maxOutputTokens{ 20 }; // The output is just a number
    };

    class ModelClient
    {
    private:
        ClientConfig config;
        httplib::Client client;
        
    public:
        explicit ModelClient(const ClientConfig& clientConfig);

        std::string ask(const std::string& prompt,
            const std::optional<std::string>& instructions = std::nullopt,
            std::optional<int> maxOutputTokens = std::nullopt);

    private:
        std::string buildRequest(const std::string& prompt,
            const std::optional<std::string>& instructions,
            int max_output_tokens);

        std::string parseResponse(const std::string& body);
    };
} // namespace llmclient

using Client = llmclient::ModelClient;