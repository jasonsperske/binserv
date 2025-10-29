#pragma once

#include "module.h"
#include <memory>
#include <string>

// Forward declarations
class Request;
class Response;

class FaviconHandler : public Module
{
public:
    FaviconHandler(const std::string &faviconPath = "favicon.ico");
    std::unique_ptr<Response> process(std::unique_ptr<Request> request) override;
    std::string getName() const override;

private:
    std::string faviconPath;
    bool fileExists(const std::string &path);
};
