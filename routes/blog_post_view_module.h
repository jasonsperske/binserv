#pragma once

#include "module.h"
#include <memory>
#include <string>

// Forward declarations
class Request;
class Response;

class BlogPostViewModule : public Module {
public:
    std::unique_ptr<Response> process(std::unique_ptr<Request> request) override;
    std::string getName() const override;
    
private:
    int extractPostIdFromPath(const std::string& path);
    std::string formatTimestamp(const std::string& timestamp);
};
