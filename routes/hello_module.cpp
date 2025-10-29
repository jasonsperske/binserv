#include "hello_module.h"
#include "request_response.h"

std::unique_ptr<Response> HelloModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("text/html");
    response->writeLine("<html><body>");
    response->writeLine("<h1>Hello from HelloModule!</h1>");
    response->writeLine("<p>Method: " + request->getMethod() + "</p>");
    response->writeLine("<p>Path: " + request->getPath() + "</p>");
    response->writeLine("</body></html>");
    return response;
}

std::string HelloModule::getName() const
{
    return "HelloModule";
}
