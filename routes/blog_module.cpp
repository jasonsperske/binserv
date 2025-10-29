#include "blog_module.h"
#include "blog_posts_module.h"
#include "blog_create_module.h"
#include "blog_about_module.h"
#include "blog_root_module.h"
#include "blog_api_module.h"
#include "blog_post_view_module.h"
#include "request_response.h"
#include <iostream>

BlogModule::BlogModule()
{
    router = std::make_unique<Router>("/blog");

    // Mount child routes
    router->mount("/", std::make_unique<BlogRootModule>());
    router->mount("/posts", std::make_unique<BlogPostsModule>());
    router->mount("/create", std::make_unique<BlogCreateModule>());
    router->mount("/about", std::make_unique<BlogAboutModule>());
    router->mount("/api/posts", std::make_unique<BlogApiModule>());

    // Mount dynamic route for individual blog posts
    router->mountDynamic("/posts/[0-9]+", std::make_unique<BlogPostViewModule>());
}

std::unique_ptr<Response> BlogModule::process(std::unique_ptr<Request> request)
{
    // Always let the router handle the request since it has child routes
    if (hasChildRoutes())
    {
        return router->processRequest(std::move(request));
    }

    // This should not be reached since we always have child routes
    auto response = std::make_unique<Response>();
    response->setStatus("404 Not Found");
    response->setContentType("text/html");
    response->writeLine("<html><body><h1>404 Not Found</h1></body></html>");
    return response;
}

std::string BlogModule::getName() const
{
    return "BlogModule";
}

Router *BlogModule::getRouter()
{
    return router.get();
}

bool BlogModule::hasChildRoutes() const
{
    return router->hasRoutes();
}
