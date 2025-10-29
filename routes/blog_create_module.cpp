#include "blog_create_module.h"
#include "request_response.h"

std::unique_ptr<Response> BlogCreateModule::process(std::unique_ptr<Request> request)
{
    auto response = std::make_unique<Response>();
    response->setContentType("text/html");
    response->writeLine("<html><head>");
    response->writeLine("<title>Create Blog Post</title>");
    response->writeLine("<link rel='stylesheet' href='/static/blog.css'>");
    response->writeLine("</head><body>");
    response->writeLine("<h1>Create New Blog Post</h1>");
    response->writeLine("<div id=\"message\"></div>");
    response->writeLine("<form id=\"blogForm\">");
    response->writeLine("<p><label>Title: <input type=\"text\" name=\"title\" required></label></p>");
    response->writeLine("<p><label>Author: <input type=\"text\" name=\"author\" placeholder=\"Anonymous\"></label></p>");
    response->writeLine("<p><label>Content:<br><textarea name=\"content\" rows=\"10\" cols=\"50\" required></textarea></label></p>");
    response->writeLine("<p><button type=\"submit\">Create Post</button></p>");
    response->writeLine("</form>");
    response->writeLine("<p><a href=\"/blog\">← Back to Blog</a></p>");

    // Add JavaScript for form submission
    response->writeLine("<script src='/static/blog.js'></script>");

    response->writeLine("</body></html>");
    return response;
}

std::string BlogCreateModule::getName() const
{
    return "BlogCreateModule";
}
