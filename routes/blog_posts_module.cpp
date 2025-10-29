#include "blog_posts_module.h"
#include "request_response.h"
#include "database_manager.h"
#include <iostream>

std::unique_ptr<Response> BlogPostsModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("text/html");

    // Initialize database
    DatabaseManager db;
    if (!db.connect())
    {
        response->writeLine("<html><body>");
        response->writeLine("<h1>Database Error</h1>");
        response->writeLine("<p>Could not connect to database.</p>");
        response->writeLine("<p><a href='/blog'>← Back to Blog</a></p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Setup database if needed
    if (!db.setupDatabase())
    {
        response->writeLine("<html><body>");
        response->writeLine("<h1>Database Setup Error</h1>");
        response->writeLine("<p>Could not setup database.</p>");
        response->writeLine("<p><a href='/blog'>← Back to Blog</a></p>");
        response->writeLine("</body></html>");
        return response;
    }

    // Get all blog posts from database
    auto posts = db.getAllBlogPosts();

    response->writeLine("<html>");
    response->writeLine("<head>");
    response->writeLine("<title>Blog Posts</title>");
    response->writeLine("<link rel='stylesheet' href='/static/blog.css'>");
    response->writeLine("</head>");
    response->writeLine("<body>");
    response->writeLine("<h1>Blog Posts</h1>");
    response->writeLine("<p>Here are the latest blog posts:</p>");

    if (posts.empty())
    {
        response->writeLine("<p><em>No blog posts found.</em></p>");
    }
    else
    {
        response->writeLine("<ul>");
        for (const auto &post : posts)
        {
            response->writeLine("<li>");
            response->writeLine("<h3><a href='/blog/posts/" + std::to_string(post.id) + "'>" + post.title + "</a></h3>");
            response->writeLine("<p><strong>Author:</strong> " + post.author + " | <strong>Date:</strong> " + post.createdAt + "</p>");
            response->writeLine("<p>" + post.content.substr(0, 150) + (post.content.length() > 150 ? "..." : "") + "</p>");
            response->writeLine("</li>");
        }
        response->writeLine("</ul>");
    }

    response->writeLine("<p><a href='/blog'>← Back to Blog</a></p>");
    response->writeLine("</body></html>");
    return response;
}

std::string BlogPostsModule::getName() const
{
    return "BlogPostsModule";
}
