#include <iostream>
#include <memory>
#include <unordered_map>
#include <string>
#include <functional>
#include <sstream>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

// Include our modular components
#include "routes/module.h"
#include "routes/request_response.h"
#include "routes/router.h"
#include "routes/hello_module.h"
#include "routes/api_module.h"
#include "routes/blog_module.h"
#include "routes/static_content_module.h"
#include "routes/root_redirect_module.h"
#include "routes/favicon_handler.h"

// Server class
class NetworkServer
{
private:
    std::unordered_map<std::string, std::unique_ptr<Module>> modules;
    int serverSocket;
    int port;
    bool running;

public:
    NetworkServer(int port = 8080) : port(port), running(false)
    {
#ifdef _WIN32
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
    }

    ~NetworkServer()
    {
        stop();
#ifdef _WIN32
        WSACleanup();
#endif
    }

    void registerModule(const std::string &path, std::unique_ptr<Module> module)
    {
        modules[path] = std::move(module);
        std::cout << "Registered module '" << modules[path]->getName() << "' at path: " << path << std::endl;
    }

    void start()
    {
#ifdef _WIN32
        serverSocket = static_cast<int>(socket(AF_INET, SOCK_STREAM, 0));
#else
        serverSocket = socket(AF_INET, SOCK_STREAM, 0);
#endif
        if (serverSocket < 0)
        {
            std::cerr << "Failed to create socket" << std::endl;
            return;
        }

        int opt = 1;
#ifdef _WIN32
        setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));
#else
        setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif

        sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(static_cast<u_short>(port));

        if (bind(serverSocket, (sockaddr *)&address, sizeof(address)) < 0)
        {
            std::cerr << "Failed to bind to port " << port << std::endl;
            return;
        }

        if (listen(serverSocket, 3) < 0)
        {
            std::cerr << "Failed to listen on socket" << std::endl;
            return;
        }

        running = true;
        std::cout << "Server started on port " << port << std::endl;

        while (running)
        {
            sockaddr_in clientAddress;
            socklen_t clientAddressLen = sizeof(clientAddress);

            int clientSocket;
#ifdef _WIN32
            clientSocket = static_cast<int>(accept(serverSocket, (sockaddr *)&clientAddress, &clientAddressLen));
#else
            clientSocket = accept(serverSocket, (sockaddr *)&clientAddress, &clientAddressLen);
#endif
            if (clientSocket < 0)
            {
                if (running)
                {
                    std::cerr << "Failed to accept connection" << std::endl;
                }
                continue;
            }

            // Handle client in a separate thread
            std::thread clientThread(&NetworkServer::handleClient, this, clientSocket);
            clientThread.detach();
        }
    }

    void stop()
    {
        running = false;
        if (serverSocket >= 0)
        {
#ifdef _WIN32
            closesocket(serverSocket);
#else
            close(serverSocket);
#endif
        }
    }

private:
    void handleClient(int clientSocket)
    {
        char buffer[4096];
        std::string requestData;

        // Read the request
        int bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesRead > 0)
        {
            buffer[bytesRead] = '\0';
            requestData = std::string(buffer);
        }

        // Parse request and find matching module
        auto request = std::make_unique<Request>(requestData);
        std::string path = request->getPath();

        // Find the best matching module
        std::string matchedPath = "";
        for (const auto &pair : modules)
        {
            if (path.find(pair.first) == 0)
            {
                if (pair.first.length() > matchedPath.length())
                {
                    matchedPath = pair.first;
                }
            }
        }

        std::unique_ptr<Response> response;
        if (!matchedPath.empty() && modules.find(matchedPath) != modules.end())
        {
            auto module = modules[matchedPath].get();

            // Check if this module has child routes
            if (module->hasChildRoutes() && module->getRouter())
            {
                // Let the module's router handle the request
                response = module->getRouter()->processRequest(std::move(request));
            }
            else
            {
                // Process with the module directly
                response = module->process(std::move(request));
            }
        }
        else
        {
            // Default 404 response
            response = std::make_unique<Response>();
            response->setStatus("404 Not Found");
            response->setContentType("text/html");
            response->writeLine("<html><body><h1>404 Not Found</h1></body></html>");
        }

        // Send response
        std::string responseStr = response->getResponse();
#ifdef _WIN32
        send(clientSocket, responseStr.c_str(), static_cast<int>(responseStr.length()), 0);
#else
        send(clientSocket, responseStr.c_str(), responseStr.length(), 0);
#endif

#ifdef _WIN32
        closesocket(clientSocket);
#else
        close(clientSocket);
#endif
    }
};

int main()
{
    NetworkServer server(8000);

    // Register URL handlers in modules
    server.registerModule("/", std::make_unique<RootRedirectModule>());
    server.registerModule("/favicon.ico", std::make_unique<FaviconHandler>());
    server.registerModule("/hello", std::make_unique<HelloModule>());
    server.registerModule("/api", std::make_unique<ApiModule>());
    server.registerModule("/blog", std::make_unique<BlogModule>());
    server.registerModule("/static", std::make_unique<StaticContentModule>());

    std::cout << "Starting network server..." << std::endl;
    std::cout << "Available endpoints:" << std::endl;
    std::cout << "  http://localhost:8000/ (redirects to /blog)" << std::endl;
    std::cout << "  http://localhost:8000/favicon.ico" << std::endl;
    std::cout << "  http://localhost:8000/hello" << std::endl;
    std::cout << "  http://localhost:8000/api" << std::endl;
    std::cout << "  http://localhost:8000/blog" << std::endl;
    std::cout << "  http://localhost:8000/blog/posts" << std::endl;
    std::cout << "  http://localhost:8000/blog/create" << std::endl;
    std::cout << "  http://localhost:8000/blog/about" << std::endl;
    std::cout << "  http://localhost:8000/static/* (static files)" << std::endl;
    std::cout << "Press Ctrl+C to stop the server" << std::endl;

    server.start();

    return 0;
}