#pragma once

#include <string>
#include <sstream>
#include <memory>
#include <unordered_map>

// Basic stream interface for input/output
class Stream
{
public:
    virtual ~Stream() = default;
    virtual std::string read() = 0;
    virtual void write(const std::string &data) = 0;
    virtual bool isOpen() const = 0;
    virtual void close() = 0;
};

// HTTP Request wrapper
class Request : public Stream
{
private:
    std::string method;
    std::string path;
    std::string headers;
    std::string body;
    std::istringstream bodyStream;
    bool streamOpen;

public:
    Request(const std::string &rawRequest);
    void parseRequest(const std::string &rawRequest);

    std::string read() override;
    void write(const std::string &data) override;
    bool isOpen() const override;
    void close() override;

    const std::string &getMethod() const;
    const std::string &getPath() const;
    const std::string &getHeaders() const;
    const std::string &getBody() const;
};

// HTTP Response wrapper
class Response : public Stream
{
private:
    std::ostringstream bodyStream;
    std::ostringstream responseStream;
    std::string status;
    std::string contentType;
    std::unordered_map<std::string, std::string> headers;
    bool headersSent;
    bool streamOpen;

public:
    Response();

    std::string read() override;
    void write(const std::string &data) override;
    void writeLine(const std::string &data);
    bool isOpen() const override;
    void close() override;

    void setStatus(const std::string &newStatus);
    void setContentType(const std::string &newContentType);
    void setHeader(const std::string &name, const std::string &value);
    std::string getResponse() const;

private:
    void sendHeaders();
};
