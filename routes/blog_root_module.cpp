#include "blog_root_module.h"
#include "request_response.h"

std::unique_ptr<Response> BlogRootModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("text/html");
    response->writeLine("<html>");
    response->writeLine("<head>");
    response->writeLine("<title>Blog Module</title>");
    response->writeLine("<link rel='stylesheet' href='/static/blog.css'>");
    response->writeLine("</head>");
    response->writeLine("<body>");
    response->writeLine("<h1>Blog Module</h1>");
    response->writeLine("<p>Welcome to the blog!</p>");
    response->writeLine("<ul>");
    response->writeLine("<li><a href='/blog/posts'>View Posts</a></li>");
    response->writeLine("<li><a href='/blog/create'>Create Post</a></li>");
    response->writeLine("<li><a href='/blog/about'>About</a></li>");
    response->writeLine("</ul>");
    response->writeLine("</body></html>");
    return response;
}

std::string BlogRootModule::getName() const
{
    return "BlogRootModule";
}
