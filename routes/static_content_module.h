#pragma once

#include "module.h"
#include <memory>
#include <string>
#include <unordered_map>

// Forward declarations
class Request;
class Response;

class StaticContentModule : public Module {
public:
    StaticContentModule(const std::string& staticPath = "static");
    std::unique_ptr<Response> process(std::unique_ptr<Request> request) override;
    std::string getName() const override;
    
private:
    std::string staticPath;
    std::unordered_map<std::string, std::string> mimeTypes;
    
    void initializeMimeTypes();
    std::string getMimeType(const std::string& filePath);
    std::string urlDecode(const std::string& str);
    bool isPathSafe(const std::string& path);
    std::string getFileExtension(const std::string& filePath);
};
