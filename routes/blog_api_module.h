#pragma once

#include "module.h"
#include <memory>
#include <string>

// Forward declarations
class Request;
class Response;

class BlogApiModule : public Module {
public:
    std::unique_ptr<Response> process(std::unique_ptr<Request> request) override;
    std::string getName() const override;
    
private:
    std::unique_ptr<Response> handleCreatePost(std::unique_ptr<Request> request);
    std::unique_ptr<Response> handleGetPosts(std::unique_ptr<Request> request);
    std::unique_ptr<Response> handleGetPost(std::unique_ptr<Request> request);
    std::unique_ptr<Response> handleUpdatePost(std::unique_ptr<Request> request);
    std::unique_ptr<Response> handleDeletePost(std::unique_ptr<Request> request);
    std::string parseFormData(const std::string& body);
    std::string getValueFromFormData(const std::string& formData, const std::string& key);
};
