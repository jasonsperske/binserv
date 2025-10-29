#include "blog_post_view_module.h"
#include "request_response.h"
#include "database_manager.h"
#include <iostream>
#include <sstream>
#include <algorithm>

std::unique_ptr<Response> BlogPostViewModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("text/html");

    // Extract post ID from the path
    std::string path = request->getPath();
    int postId = extractPostIdFromPath(path);

    if (postId <= 0)
    {
        response->setStatus("400 Bad Request");
        response->writeLine("<html><head><title>Invalid Post ID</title></head><body>");
        response->writeLine("<h1>Invalid Post ID</h1>");
        response->writeLine("<p>The post ID must be a positive number.</p>");
        response->writeLine("<p><a href='/blog'>← Back to Blog</a></p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Initialize database
    DatabaseManager db;
    if (!db.connect())
    {
        response->setStatus("500 Internal Server Error");
        response->writeLine("<html><head><title>Database Error</title></head><body>");
        response->writeLine("<h1>Database Error</h1>");
        response->writeLine("<p>Could not connect to database.</p>");
        response->writeLine("<p><a href='/blog'>← Back to Blog</a></p>");
        response->writeLine("</body></html>");
        return response;
    }

    if (!db.setupDatabase())
    {
        response->setStatus("500 Internal Server Error");
        response->writeLine("<html><head><title>Database Setup Error</title></head><body>");
        response->writeLine("<h1>Database Setup Error</h1>");
        response->writeLine("<p>Could not setup database.</p>");
        response->writeLine("<p><a href='/blog'>← Back to Blog</a></p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Get the blog post
    auto post = db.getBlogPostById(postId);

    if (post.id == 0)
    {
        response->setStatus("404 Not Found");
        response->writeLine("<html><head><title>Post Not Found</title></head><body>");
        response->writeLine("<h1>Post Not Found</h1>");
        response->writeLine("<p>The requested blog post could not be found.</p>");
        response->writeLine("<p><a href='/blog'>← Back to Blog</a></p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Render the blog post
    response->writeLine("<html><head>");
    response->writeLine("<title>" + post.title + " - Blog</title>");
    response->writeLine("<link rel='stylesheet' href='/static/blog.css'>");
    response->writeLine("</head><body>");

    // Post header
    response->writeLine("<div class='post-header'>");
    response->writeLine("<h1 class='post-title'>" + post.title + "</h1>");
    response->writeLine("<div class='post-meta'>");
    response->writeLine("<strong>Author:</strong> " + post.author + " | ");
    response->writeLine("<strong>Published:</strong> " + formatTimestamp(post.createdAt));
    if (post.updatedAt != post.createdAt)
    {
        response->writeLine(" | <strong>Updated:</strong> " + formatTimestamp(post.updatedAt));
    }
    response->writeLine("</div>");
    response->writeLine("</div>");

    // Post content
    response->writeLine("<div class='post-content'>");

    // Convert content to HTML (basic conversion)
    std::string htmlContent = post.content;

    // Convert line breaks to <br> tags
    size_t pos = 0;
    while ((pos = htmlContent.find("\n", pos)) != std::string::npos)
    {
        htmlContent.replace(pos, 1, "<br>");
        pos += 4; // Length of "<br>"
    }

    // Convert double line breaks to paragraphs
    pos = 0;
    while ((pos = htmlContent.find("<br><br>", pos)) != std::string::npos)
    {
        htmlContent.replace(pos, 8, "</p><p>");
        pos += 7; // Length of "</p><p>"
    }

    // Wrap in paragraph tags
    if (!htmlContent.empty())
    {
        htmlContent = "<p>" + htmlContent + "</p>";
    }

    response->writeLine(htmlContent);
    response->writeLine("</div>");

    // Navigation
    response->writeLine("<div class='navigation'>");
    response->writeLine("<a href='/blog'>← Back to Blog</a>");
    response->writeLine("<a href='/blog/posts'>← All Posts</a>");
    response->writeLine("<a href='/blog/create'>+ Create New Post</a>");
    response->writeLine("</div>");

    response->writeLine("</body></html>");
    return response;
}

int BlogPostViewModule::extractPostIdFromPath(const std::string &path)
{
    // Expected path format: /blog/posts/123
    // We need to extract the number at the end

    size_t lastSlash = path.find_last_of('/');
    if (lastSlash == std::string::npos)
    {
        return -1;
    }

    std::string idStr = path.substr(lastSlash + 1);

    try
    {
        return std::stoi(idStr);
    }
    catch (const std::exception &e)
    {
        (void)e; // Suppress unused parameter warning
        return -1;
    }
}

std::string BlogPostViewModule::formatTimestamp(const std::string &timestamp)
{
    // Basic timestamp formatting
    // Input format: "2024-10-26 22:44:44"
    // Output format: "October 26, 2024 at 10:44 PM"

    if (timestamp.empty())
    {
        return "Unknown";
    }

    // For now, return the timestamp as-is
    // In a real application, you'd parse and format it properly
    return timestamp;
}

std::string BlogPostViewModule::getName() const
{
    return "BlogPostViewModule";
}
