#pragma once

#include "module.h"
#include <memory>
#include <string>

// Forward declarations
class Request;
class Response;

class RootRedirectModule : public Module
{
public:
    RootRedirectModule(const std::string &redirectUrl = "/blog");
    std::unique_ptr<Response> process(std::unique_ptr<Request> request) override;
    std::string getName() const override;

private:
    std::string redirectUrl;
};
