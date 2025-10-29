#include "root_redirect_module.h"
#include "request_response.h"

RootRedirectModule::RootRedirectModule(const std::string &redirectUrl)
    : redirectUrl(redirectUrl)
{
}

std::unique_ptr<Response> RootRedirectModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();

    // Set 302 Found status (temporary redirect)
    response->setStatus("302 Found");

    // Set the Location header for the redirect
    response->setHeader("Location", redirectUrl);

    // Add a simple HTML body for browsers that don't follow redirects
    response->setContentType("text/html; charset=utf-8");
    response->writeLine("<!DOCTYPE html>");
    response->writeLine("<html><head>");
    response->writeLine("<title>Redirecting...</title>");
    response->writeLine("<meta http-equiv=\"refresh\" content=\"0; url=" + redirectUrl + "\">");
    response->writeLine("</head><body>");
    response->writeLine("<h1>Redirecting...</h1>");
    response->writeLine("<p>If you are not redirected automatically, <a href=\"" + redirectUrl + "\">click here</a>.</p>");
    response->writeLine("</body></html>");

    return response;
}

std::string RootRedirectModule::getName() const
{
    return "RootRedirectModule";
}
