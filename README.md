# Network Server

A modular C++ network server that provides a common entry point for registering URL handlers through modules. Each module takes a basic stream as input and returns a stream as output.

## Features

- **Modular Architecture**: Register URL handlers through modules
- **Stream-based I/O**: Each module works with input/output streams
- **Cross-platform**: Works on Windows and Unix-like systems
- **HTTP Support**: Built-in HTTP request/response handling with UTF-8 charset
- **Thread-safe**: Handles multiple concurrent connections
- **Easy Extension**: Simple interface for creating new modules

## Architecture

### Core Components

1. **Stream Interface**: Base class for input/output operations (`routes/request_response.h`)
2. **Module Interface**: Abstract base class for all modules (`routes/module.h`)
3. **NetworkServer**: Main server class that manages connections and routing (`index.cpp`)
4. **Request/Response**: HTTP-specific stream implementations (`routes/request_response.h`)

### Module System

Each module must implement the `Module` interface:

```cpp
class Module {
public:
    virtual ~Module() = default;
    virtual std::unique_ptr<Response> process(std::unique_ptr<Request> request) = 0;
    virtual std::string getName() const = 0;
};
```

### Project Structure

```
binserv/
├── index.cpp                 # Main server entry point
├── CMakeLists.txt           # Build configuration
├── routes/                  # Module directory
│   ├── module.h            # Base module interface
│   ├── request_response.h  # Stream and HTTP classes
│   ├── request_response.cpp
│   ├── router.h            # Router for child routes
│   ├── hello_module.h      # Hello module
│   ├── hello_module.cpp
│   ├── api_module.h        # API module
│   ├── api_module.cpp
│   ├── blog_module.h       # Blog module (with child routes)
│   ├── blog_module.cpp
│   ├── blog_posts_module.h # Blog child modules
│   ├── blog_posts_module.cpp
│   ├── blog_create_module.h
│   ├── blog_create_module.cpp
│   ├── blog_about_module.h
│   └── blog_about_module.cpp
└── README.md               # This file
```

## Building

### Prerequisites

- CMake 3.10 or higher
- C++17 compatible compiler
- Windows: Visual Studio or MinGW
- Linux/macOS: GCC or Clang

### Build Instructions

#### Windows (PowerShell)

```powershell
.\build.ps1
```

#### Linux/macOS

```bash
chmod +x build.sh
./build.sh
```

#### Manual Build

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Usage

### Running the Server

```bash
# Linux/macOS
./build/bin/server

# Windows
.\build\bin\Release\server.exe
```

The server will start on port 8080 by default.

### Available Endpoints

- `http://localhost:8080/hello` - HelloModule (HTML response)
- `http://localhost:8080/api` - ApiModule (JSON response)
- `http://localhost:8080/blog` - BlogModule (HTML response with navigation)
- `http://localhost:8080/blog/posts` - BlogPostsModule (List of blog posts)
- `http://localhost:8080/blog/create` - BlogCreateModule (Create new post form)
- `http://localhost:8080/blog/about` - BlogAboutModule (About page)

### Creating Custom Modules

1. Create header file in `routes/` directory (e.g., `routes/my_module.h`)
2. Create implementation file (e.g., `routes/my_module.cpp`)
3. Implement the `Module` interface
4. Add the new source file to `CMakeLists.txt`
5. Register your module in `main()`:

```cpp
// routes/my_module.h
#pragma once
#include "module.h"
#include <memory>
#include <string>

class MyModule : public Module {
public:
    std::unique_ptr<Response> process(std::unique_ptr<Request> request) override;
    std::string getName() const override;
};

// routes/my_module.cpp
#include "my_module.h"
#include "request_response.h"

std::unique_ptr<Response> MyModule::process(std::unique_ptr<Request> request) {
    auto response = std::make_unique<Response>();
    response->setContentType("text/plain");
    response->writeLine("Hello from MyModule!");
    return response;
}

std::string MyModule::getName() const {
    return "MyModule";
}

// In index.cpp main():
server.registerModule("/mypath", std::make_unique<MyModule>());
```

### Creating Modules with Child Routes

Modules can mount child routes using the `Router` class. This allows for hierarchical routing where modules can have their own sub-modules:

```cpp
// routes/parent_module.h
#pragma once
#include "module.h"
#include "router.h"
#include <memory>

class ParentModule : public Module {
private:
    std::unique_ptr<Router> router;

public:
    ParentModule();
    std::unique_ptr<Response> process(std::unique_ptr<Request> request) override;
    std::string getName() const override;
    Router* getRouter() override;
    bool hasChildRoutes() const override;
};

// routes/parent_module.cpp
#include "parent_module.h"
#include "child_module.h"  // Your child modules
#include "request_response.h"

ParentModule::ParentModule() {
    router = std::make_unique<Router>("/parent");

    // Mount child routes
    router->mount("/child1", std::make_unique<ChildModule1>());
    router->mount("/child2", std::make_unique<ChildModule2>());
}

std::unique_ptr<Response> ParentModule::process(std::unique_ptr<Request> request) {
    // Let the router handle child routes
    if (hasChildRoutes()) {
        return router->processRequest(std::move(request));
    }

    // Handle parent route directly
    auto response = std::make_unique<Response>();
    response->setContentType("text/html");
    response->writeLine("<h1>Parent Module</h1>");
    return response;
}

Router* ParentModule::getRouter() {
    return router.get();
}

bool ParentModule::hasChildRoutes() const {
    return router->hasRoutes();
}
```

This creates a hierarchical structure:

- `/parent` - Handled by ParentModule directly
- `/parent/child1` - Handled by ChildModule1
- `/parent/child2` - Handled by ChildModule2

## API Reference

### Stream Interface

- `read()`: Read data from the stream
- `write(data)`: Write data to the stream
- `isOpen()`: Check if stream is open
- `close()`: Close the stream

### Request Class

- `getMethod()`: Get HTTP method (GET, POST, etc.)
- `getPath()`: Get request path
- `getHeaders()`: Get HTTP headers
- `getBody()`: Get request body

### Response Class

- `setStatus(status)`: Set HTTP status code
- `setContentType(type)`: Set content type (automatically adds charset=utf-8 for text-based types)
- `writeLine(data)`: Write a line of data
- `getResponse()`: Get complete HTTP response

### Router Class

- `mount(path, module)`: Mount a child module at the specified path
- `processRequest(request)`: Process a request by finding the best matching route
- `getRoutes()`: Get list of all registered routes
- `hasRoutes()`: Check if router has any routes

## Example Output

When you visit `http://localhost:8080/hello`, you'll see:

```html
<html>
  <body>
    <h1>Hello from HelloModule!</h1>
    <p>Method: GET</p>
    <p>Path: /hello</p>
  </body>
</html>
```

When you visit `http://localhost:8080/api`, you'll see:

```json
{
  "status": "success",
  "message": "API endpoint reached",
  "method": "GET",
  "path": "/api"
}
```

## License

This project is open source and available under the MIT License.
