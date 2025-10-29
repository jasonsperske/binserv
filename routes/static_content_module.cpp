#include "static_content_module.h"
#include "request_response.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>

StaticContentModule::StaticContentModule(const std::string &staticPath)
    : staticPath(staticPath)
{
    initializeMimeTypes();
}

std::unique_ptr<Response> StaticContentModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();

    std::string requestPath = request->getPath();

    // Remove leading slash and decode URL
    if (!requestPath.empty() && requestPath[0] == '/')
    {
        requestPath = requestPath.substr(1);
    }

    requestPath = urlDecode(requestPath);

    // Remove the "static/" prefix if present (since we're already in the static module)
    if (requestPath.find("static/") == 0)
    {
        requestPath = requestPath.substr(7); // Remove "static/" (7 characters)
    }

    // Security check - prevent directory traversal
    if (!isPathSafe(requestPath))
    {
        response->setStatus("403 Forbidden");
        response->setContentType("text/html");
        response->writeLine("<html><body>");
        response->writeLine("<h1>403 Forbidden</h1>");
        response->writeLine("<p>Access denied - invalid path.</p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Construct full file path
    std::string fullPath = staticPath + "/" + requestPath;

    // Try to open the file
    std::ifstream file(fullPath, std::ios::binary);
    if (!file.is_open())
    {
        response->setStatus("404 Not Found");
        response->setContentType("text/html");
        response->writeLine("<html><body>");
        response->writeLine("<h1>404 Not Found</h1>");
        response->writeLine("<p>File not found: " + requestPath + "</p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Determine MIME type
    std::string mimeType = getMimeType(requestPath);
    response->setContentType(mimeType);

    // Read file content
    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    file.close();

    // Write content to response
    response->write(content);

    return response;
}

std::string StaticContentModule::getName() const
{
    return "StaticContentModule";
}

void StaticContentModule::initializeMimeTypes()
{
    // Common MIME types
    mimeTypes[".html"] = "text/html; charset=utf-8";
    mimeTypes[".htm"] = "text/html; charset=utf-8";
    mimeTypes[".css"] = "text/css; charset=utf-8";
    mimeTypes[".js"] = "application/javascript; charset=utf-8";
    mimeTypes[".json"] = "application/json; charset=utf-8";
    mimeTypes[".xml"] = "application/xml; charset=utf-8";
    mimeTypes[".txt"] = "text/plain; charset=utf-8";
    mimeTypes[".md"] = "text/markdown; charset=utf-8";

    // Images
    mimeTypes[".jpg"] = "image/jpeg";
    mimeTypes[".jpeg"] = "image/jpeg";
    mimeTypes[".png"] = "image/png";
    mimeTypes[".gif"] = "image/gif";
    mimeTypes[".svg"] = "image/svg+xml";
    mimeTypes[".webp"] = "image/webp";
    mimeTypes[".ico"] = "image/x-icon";
    mimeTypes[".bmp"] = "image/bmp";

    // Fonts
    mimeTypes[".woff"] = "font/woff";
    mimeTypes[".woff2"] = "font/woff2";
    mimeTypes[".ttf"] = "font/ttf";
    mimeTypes[".eot"] = "application/vnd.ms-fontobject";

    // Documents
    mimeTypes[".pdf"] = "application/pdf";
    mimeTypes[".doc"] = "application/msword";
    mimeTypes[".docx"] = "application/vnd.openxmlformats-officedocument.wordprocessingml.document";
    mimeTypes[".xls"] = "application/vnd.ms-excel";
    mimeTypes[".xlsx"] = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
    mimeTypes[".ppt"] = "application/vnd.ms-powerpoint";
    mimeTypes[".pptx"] = "application/vnd.openxmlformats-officedocument.presentationml.presentation";

    // Archives
    mimeTypes[".zip"] = "application/zip";
    mimeTypes[".tar"] = "application/x-tar";
    mimeTypes[".gz"] = "application/gzip";
    mimeTypes[".rar"] = "application/vnd.rar";

    // Audio/Video
    mimeTypes[".mp3"] = "audio/mpeg";
    mimeTypes[".wav"] = "audio/wav";
    mimeTypes[".ogg"] = "audio/ogg";
    mimeTypes[".mp4"] = "video/mp4";
    mimeTypes[".avi"] = "video/x-msvideo";
    mimeTypes[".mov"] = "video/quicktime";
    mimeTypes[".webm"] = "video/webm";
}

std::string StaticContentModule::getMimeType(const std::string &filePath)
{
    std::string extension = getFileExtension(filePath);

    // Convert to lowercase
    std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char c)
                   { return std::tolower(c); });

    auto it = mimeTypes.find(extension);
    if (it != mimeTypes.end())
    {
        return it->second;
    }

    // Default to binary if unknown
    return "application/octet-stream";
}

std::string StaticContentModule::urlDecode(const std::string &str)
{
    std::string result;
    result.reserve(str.length());

    for (size_t i = 0; i < str.length(); ++i)
    {
        if (str[i] == '%' && i + 2 < str.length())
        {
            std::string hex = str.substr(i + 1, 2);
            char decodedChar = static_cast<char>(std::stoi(hex, nullptr, 16));
            result += decodedChar;
            i += 2;
        }
        else if (str[i] == '+')
        {
            result += ' ';
        }
        else
        {
            result += str[i];
        }
    }

    return result;
}

bool StaticContentModule::isPathSafe(const std::string &path)
{
    // Check for directory traversal attempts
    if (path.find("..") != std::string::npos)
    {
        return false;
    }

    // Check for absolute paths
    if (!path.empty() && (path[0] == '/' || path[0] == '\\'))
    {
        return false;
    }

    // Check for drive letters (Windows)
    if (path.length() >= 2 && path[1] == ':' &&
        ((path[0] >= 'A' && path[0] <= 'Z') || (path[0] >= 'a' && path[0] <= 'z')))
    {
        return false;
    }

    return true;
}

std::string StaticContentModule::getFileExtension(const std::string &filePath)
{
    size_t lastDot = filePath.find_last_of('.');
    if (lastDot == std::string::npos)
    {
        return "";
    }
    return filePath.substr(lastDot);
}
