#pragma once

#include <memory>
#include <string>

// Forward declarations
class Request;
class Response;
class Router;

// Base Module interface
class Module
{
public:
    virtual ~Module() = default;
    virtual std::unique_ptr<Response> process(std::unique_ptr<Request> request) = 0;
    virtual std::string getName() const = 0;

    // Optional method for modules that support child routes
    virtual Router *getRouter() { return nullptr; }

    // Method to check if this module has child routes
    virtual bool hasChildRoutes() const { return false; }
};
