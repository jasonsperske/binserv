#include "blog_api_module.h"
#include "request_response.h"
#include "database_manager.h"
#include <iostream>
#include <sstream>
#include <algorithm>

std::unique_ptr<Response> BlogApiModule::process(std::unique_ptr<Request> request)
{
    std::string method = request->getMethod();
    std::string path = request->getPath();

    // Route based on HTTP method and path
    if (method == "POST" && path == "/blog/api/posts")
    {
        return handleCreatePost(std::move(request));
    }
    else if (method == "GET" && path == "/blog/api/posts")
    {
        return handleGetPosts(std::move(request));
    }
    else if (method == "GET" && path.find("/blog/api/posts/") == 0)
    {
        return handleGetPost(std::move(request));
    }
    else if (method == "PUT" && path.find("/blog/api/posts/") == 0)
    {
        return handleUpdatePost(std::move(request));
    }
    else if (method == "DELETE" && path.find("/blog/api/posts/") == 0)
    {
        return handleDeletePost(std::move(request));
    }

    // Default 404 response
    auto response = std::make_unique<Response>();
    response->setStatus("404 Not Found");
    response->setContentType("application/json");
    response->writeLine("{");
    response->writeLine("  \"error\": \"Not Found\",");
    response->writeLine("  \"message\": \"API endpoint not found\"");
    response->writeLine("}");
    return response;
}

std::unique_ptr<Response> BlogApiModule::handleCreatePost(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("application/json");

    // Initialize database
    DatabaseManager db;
    if (!db.connect())
    {
        response->setStatus("500 Internal Server Error");
        response->writeLine("{");
        response->writeLine("  \"error\": \"Database Error\",");
        response->writeLine("  \"message\": \"Could not connect to database\"");
        response->writeLine("}");
        return response;
    }

    if (!db.setupDatabase())
    {
        response->setStatus("500 Internal Server Error");
        response->writeLine("{");
        response->writeLine("  \"error\": \"Database Setup Error\",");
        response->writeLine("  \"message\": \"Could not setup database\"");
        response->writeLine("}");
        return response;
    }

    // Parse form data
    std::string body = request->getBody();
    std::string formData = parseFormData(body);

    std::string title = getValueFromFormData(formData, "title");
    std::string content = getValueFromFormData(formData, "content");
    std::string author = getValueFromFormData(formData, "author");

    if (author.empty())
    {
        author = "Anonymous";
    }

    // Validate required fields
    if (title.empty() || content.empty())
    {
        response->setStatus("400 Bad Request");
        response->writeLine("{");
        response->writeLine("  \"error\": \"Validation Error\",");
        response->writeLine("  \"message\": \"Title and content are required\"");
        response->writeLine("}");
        return response;
    }

    // Create the blog post
    if (db.createBlogPost(title, content, author))
    {
        response->setStatus("201 Created");
        response->writeLine("{");
        response->writeLine("  \"success\": true,");
        response->writeLine("  \"message\": \"Blog post created successfully\",");
        response->writeLine("  \"data\": {");
        response->writeLine("    \"title\": \"" + title + "\",");
        response->writeLine("    \"author\": \"" + author + "\"");
        response->writeLine("  }");
        response->writeLine("}");
    }
    else
    {
        response->setStatus("500 Internal Server Error");
        response->writeLine("{");
        response->writeLine("  \"error\": \"Database Error\",");
        response->writeLine("  \"message\": \"Failed to create blog post\"");
        response->writeLine("}");
    }

    return response;
}

std::unique_ptr<Response> BlogApiModule::handleGetPosts(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("application/json");

    // Initialize database
    DatabaseManager db;
    if (!db.connect() || !db.setupDatabase())
    {
        response->setStatus("500 Internal Server Error");
        response->writeLine("{");
        response->writeLine("  \"error\": \"Database Error\",");
        response->writeLine("  \"message\": \"Could not connect to database\"");
        response->writeLine("}");
        return response;
    }

    // Get all blog posts
    auto posts = db.getAllBlogPosts();

    response->writeLine("{");
    response->writeLine("  \"success\": true,");
    response->writeLine("  \"data\": [");

    for (size_t i = 0; i < posts.size(); ++i)
    {
        const auto &post = posts[i];
        response->writeLine("    {");
        response->writeLine("      \"id\": " + std::to_string(post.id) + ",");
        response->writeLine("      \"title\": \"" + post.title + "\",");
        response->writeLine("      \"content\": \"" + post.content + "\",");
        response->writeLine("      \"author\": \"" + post.author + "\",");
        response->writeLine("      \"createdAt\": \"" + post.createdAt + "\",");
        response->writeLine("      \"updatedAt\": \"" + post.updatedAt + "\"");
        response->writeLine("    }" + std::string(i < posts.size() - 1 ? "," : ""));
    }

    response->writeLine("  ]");
    response->writeLine("}");

    return response;
}

std::unique_ptr<Response> BlogApiModule::handleGetPost(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("application/json");

    // Extract post ID from path
    std::string path = request->getPath();
    std::string idStr = path.substr(path.find_last_of('/') + 1);

    try
    {
        int id = std::stoi(idStr);

        // Initialize database
        DatabaseManager db;
        if (!db.connect() || !db.setupDatabase())
        {
            response->setStatus("500 Internal Server Error");
            response->writeLine("{");
            response->writeLine("  \"error\": \"Database Error\",");
            response->writeLine("  \"message\": \"Could not connect to database\"");
            response->writeLine("}");
            return response;
        }

        // Get the blog post
        auto post = db.getBlogPostById(id);

        if (post.id == 0)
        {
            response->setStatus("404 Not Found");
            response->writeLine("{");
            response->writeLine("  \"error\": \"Not Found\",");
            response->writeLine("  \"message\": \"Blog post not found\"");
            response->writeLine("}");
        }
        else
        {
            response->writeLine("{");
            response->writeLine("  \"success\": true,");
            response->writeLine("  \"data\": {");
            response->writeLine("    \"id\": " + std::to_string(post.id) + ",");
            response->writeLine("    \"title\": \"" + post.title + "\",");
            response->writeLine("    \"content\": \"" + post.content + "\",");
            response->writeLine("    \"author\": \"" + post.author + "\",");
            response->writeLine("    \"createdAt\": \"" + post.createdAt + "\",");
            response->writeLine("    \"updatedAt\": \"" + post.updatedAt + "\"");
            response->writeLine("  }");
            response->writeLine("}");
        }
    }
    catch (const std::exception &e)
    {
        (void)e; // Suppress unused parameter warning
        response->setStatus("400 Bad Request");
        response->writeLine("{");
        response->writeLine("  \"error\": \"Invalid ID\",");
        response->writeLine("  \"message\": \"Invalid post ID format\"");
        response->writeLine("}");
    }

    return response;
}

std::unique_ptr<Response> BlogApiModule::handleUpdatePost(std::unique_ptr<Request> request)
{
    // Similar implementation for PUT requests
    auto response = std::make_unique<Response>();
    response->setContentType("application/json");
    response->setStatus("501 Not Implemented");
    response->writeLine("{");
    response->writeLine("  \"error\": \"Not Implemented\",");
    response->writeLine("  \"message\": \"Update functionality not yet implemented\"");
    response->writeLine("}");
    return response;
}

std::unique_ptr<Response> BlogApiModule::handleDeletePost(std::unique_ptr<Request> request)
{
    // Similar implementation for DELETE requests
    auto response = std::make_unique<Response>();
    response->setContentType("application/json");
    response->setStatus("501 Not Implemented");
    response->writeLine("{");
    response->writeLine("  \"error\": \"Not Implemented\",");
    response->writeLine("  \"message\": \"Delete functionality not yet implemented\"");
    response->writeLine("}");
    return response;
}

std::string BlogApiModule::parseFormData(const std::string &body)
{
    // Simple form data parsing
    return body;
}

std::string BlogApiModule::getValueFromFormData(const std::string &formData, const std::string &key)
{
    std::string searchKey = key + "=";
    size_t start = formData.find(searchKey);
    if (start == std::string::npos)
    {
        return "";
    }

    start += searchKey.length();
    size_t end = formData.find("&", start);
    if (end == std::string::npos)
    {
        end = formData.length();
    }

    std::string value = formData.substr(start, end - start);

    // URL decode (basic implementation)
    std::string decoded;
    for (size_t i = 0; i < value.length(); ++i)
    {
        if (value[i] == '%' && i + 2 < value.length())
        {
            std::string hex = value.substr(i + 1, 2);
            char decodedChar = static_cast<char>(std::stoi(hex, nullptr, 16));
            decoded += decodedChar;
            i += 2;
        }
        else if (value[i] == '+')
        {
            decoded += ' ';
        }
        else
        {
            decoded += value[i];
        }
    }

    return decoded;
}

std::string BlogApiModule::getName() const
{
    return "BlogApiModule";
}
