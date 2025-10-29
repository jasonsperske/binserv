#include "blog_about_module.h"
#include "request_response.h"

std::unique_ptr<Response> BlogAboutModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("text/html");
    response->writeLine("<html>");
    response->writeLine("<head>");
    response->writeLine("<title>About This Blog</title>");
    response->writeLine("<link rel='stylesheet' href='/static/blog.css'>");
    response->writeLine("</head>");
    response->writeLine("<body>");
    response->writeLine("<h1>About This Blog</h1>");
    response->writeLine("<p>This is a demonstration of hierarchical routing in our C++ network server.</p>");
    response->writeLine("<p>The blog module demonstrates how modules can mount child routes:</p>");
    response->writeLine("<ul>");
    response->writeLine("<li><strong>/blog</strong> - Main blog page</li>");
    response->writeLine("<li><strong>/blog/posts</strong> - List of posts</li>");
    response->writeLine("<li><strong>/blog/create</strong> - Create new post</li>");
    response->writeLine("<li><strong>/blog/about</strong> - This page</li>");
    response->writeLine("</ul>");
    response->writeLine("<p><a href='/blog'>← Back to Blog</a></p>");
    response->writeLine("</body></html>");
    return response;
}

std::string BlogAboutModule::getName() const
{
    return "BlogAboutModule";
}
