#include <string>
#include <optional>

#include "httplib.h"

namespace llmclient
{
    struct ClientBase
    {
        httplib::Client client;
        std::string endpoint{ "/v1/responses" };
        std::string api_key{ "" };
        httplib::Headers headers;
        int connection_timeout{ 30 };
        int read_timeout{ 30 };
        int write_timeout{ 30 };
    };

    class ModelClient
    {
    private:
        ClientBase clientBase;
        std::string modelName{"llama3.2:3b"};
        int maxOutputTokens{20}; // The output is just a number

    public:
        explicit ModelClient(const ClientBase& client);

        std::string ask(const std::string& prompt,
            const std::optional<std::string>& instructions = std::nullopt,
            std::optional<int> maxOutputTokens = std::nullopt);

    private:
        std::string build_request(const std::string& prompt,
            const std::optional<std::string>& instructions,
            int max_output_tokens);

        std::string parse_response(const std::string& body);
    };
} // namespace llmclient

using Client = llmclient::ModelClient;