#include "Client.h"

namespace llmclient
{
    ModelClient::ModelClient(const ClienBase& client)
        : clientBase{ client }
    {
    }

    std::string ModelClient::ask(const std::string& prompt,
        const std::optional<std::string>& instructions,
        std::optional<int> maxOutputTokens)
    {
        int tokens = maxOutputTokens.value_or(this->maxOutputTokens);
    }
}