#include "api_module.h"
#include "request_response.h"

std::unique_ptr<Response> ApiModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("application/json");
    response->writeLine("{");
    response->writeLine("  \"status\": \"success\",");
    response->writeLine("  \"message\": \"API endpoint reached\",");
    response->writeLine("  \"method\": \"" + request->getMethod() + "\",");
    response->writeLine("  \"path\": \"" + request->getPath() + "\"");
    response->writeLine("}");
    return response;
}

std::string ApiModule::getName() const
{
    return "ApiModule";
}
