#pragma once

#include "module.h"
#include "router.h"
#include <memory>
#include <string>

// Forward declarations
class Request;
class Response;

class BlogModule : public Module
{
private:
    std::unique_ptr<Router> router;

public:
    BlogModule();
    ~BlogModule() = default;

    std::unique_ptr<Response> process(std::unique_ptr<Request> request) override;
    std::string getName() const override;

    Router *getRouter() override;
    bool hasChildRoutes() const override;
};
