#pragma once

#include "module.h"
#include "request_response.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <regex>

// Router class for managing child routes within modules
class Router
{
private:
    std::unordered_map<std::string, std::unique_ptr<Module>> routes;
    std::vector<std::pair<std::regex, std::unique_ptr<Module>>> dynamicRoutes;
    std::string basePath;

public:
    Router(const std::string &basePath = "") : basePath(basePath) {}

    // Mount a child route (static)
    void mount(const std::string &path, std::unique_ptr<Module> module)
    {
        routes[path] = std::move(module);
    }
    
    // Mount a dynamic route with regex pattern
    void mountDynamic(const std::string &pattern, std::unique_ptr<Module> module)
    {
        std::regex regexPattern(pattern);
        dynamicRoutes.emplace_back(std::move(regexPattern), std::move(module));
    }

    // Process a request by finding the best matching route
    std::unique_ptr<Response> processRequest(std::unique_ptr<Request> request)
    {
        std::string requestPath = request->getPath();

        // Remove the base path from the request path
        if (!basePath.empty() && requestPath.find(basePath) == 0)
        {
            requestPath = requestPath.substr(basePath.length());
            if (requestPath.empty())
            {
                requestPath = "/";
            }
        }

        // First try dynamic routes (they have higher priority)
        for (const auto &pair : dynamicRoutes)
        {
            if (std::regex_match(requestPath, pair.first))
            {
                return pair.second->process(std::move(request));
            }
        }

        // Then try static routes
        std::string matchedPath = "";
        for (const auto &pair : routes)
        {
            if (requestPath.find(pair.first) == 0)
            {
                if (pair.first.length() > matchedPath.length())
                {
                    matchedPath = pair.first;
                }
            }
        }

        if (!matchedPath.empty() && routes.find(matchedPath) != routes.end())
        {
            return routes[matchedPath]->process(std::move(request));
        }

        // No route found - return 404
        auto response = std::make_unique<Response>();
        response->setStatus("404 Not Found");
        response->setContentType("text/html");
        response->writeLine("<html><body><h1>404 Not Found</h1><p>No route found for: " + requestPath + "</p></body></html>");
        return response;
    }

    // Get all registered routes
    std::vector<std::string> getRoutes() const
    {
        std::vector<std::string> routeList;
        for (const auto &pair : routes)
        {
            routeList.push_back(basePath + pair.first);
        }
        return routeList;
    }

    // Check if router has any routes
    bool hasRoutes() const
    {
        return !routes.empty();
    }
};
