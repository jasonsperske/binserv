#include "favicon_handler.h"
#include "request_response.h"
#include <fstream>
#include <iostream>

FaviconHandler::FaviconHandler(const std::string &faviconPath)
    : faviconPath(faviconPath)
{
}

std::unique_ptr<Response> FaviconHandler::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();

    // Check if favicon.ico file exists
    if (!fileExists(faviconPath))
    {
        response->setStatus("404 Not Found");
        response->setContentType("text/html; charset=utf-8");
        response->writeLine("<!DOCTYPE html>");
        response->writeLine("<html><head><title>Favicon Not Found</title></head><body>");
        response->writeLine("<h1>404 Not Found</h1>");
        response->writeLine("<p>Favicon file not found: " + faviconPath + "</p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Try to open the favicon file
    std::ifstream file(faviconPath, std::ios::binary);
    if (!file.is_open())
    {
        response->setStatus("500 Internal Server Error");
        response->setContentType("text/html; charset=utf-8");
        response->writeLine("<!DOCTYPE html>");
        response->writeLine("<html><head><title>Server Error</title></head><body>");
        response->writeLine("<h1>500 Internal Server Error</h1>");
        response->writeLine("<p>Could not open favicon file.</p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Set correct MIME type for favicon
    response->setContentType("image/x-icon");

    // Read file content
    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    file.close();

    // Write binary content to response
    response->write(content);

    return response;
}

std::string FaviconHandler::getName() const
{
    return "FaviconHandler";
}

bool FaviconHandler::fileExists(const std::string &path)
{
    std::ifstream file(path);
    return file.good();
}
