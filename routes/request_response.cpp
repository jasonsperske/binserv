#include "request_response.h"
#include <iostream>

// Request implementation
Request::Request(const std::string &rawRequest) : streamOpen(true)
{
    parseRequest(rawRequest);
}

void Request::parseRequest(const std::string &rawRequest)
{
    std::istringstream stream(rawRequest);
    std::string line;

    // Parse first line (method, path, version)
    if (std::getline(stream, line))
    {
        std::istringstream firstLine(line);
        firstLine >> method >> path;
    }

    // Parse headers
    while (std::getline(stream, line) && line != "\r" && line != "")
    {
        headers += line + "\n";
    }

    // Parse body
    std::string bodyLine;
    while (std::getline(stream, bodyLine))
    {
        body += bodyLine + "\n";
    }

    bodyStream.str(body);
}

std::string Request::read()
{
    std::string line;
    if (std::getline(bodyStream, line))
    {
        return line;
    }
    return "";
}

void Request::write(const std::string &data)
{
    // Request is read-only
    (void)data; // Suppress unused parameter warning
}

bool Request::isOpen() const
{
    return streamOpen;
}

void Request::close()
{
    streamOpen = false;
}

const std::string &Request::getMethod() const { return method; }
const std::string &Request::getPath() const { return path; }
const std::string &Request::getHeaders() const { return headers; }
const std::string &Request::getBody() const { return body; }

// Response implementation
Response::Response() : headersSent(false), streamOpen(true), status("200 OK"), contentType("text/plain") {}

std::string Response::read()
{
    // Response is write-only
    return "";
}

void Response::write(const std::string &data)
{
    bodyStream << data;
}

void Response::writeLine(const std::string &data)
{
    write(data + "\n");
}

bool Response::isOpen() const
{
    return streamOpen;
}

void Response::close()
{
    streamOpen = false;
}

void Response::setStatus(const std::string &newStatus)
{
    this->status = newStatus;
}

void Response::setContentType(const std::string &newContentType)
{
    this->contentType = newContentType;
}

void Response::setHeader(const std::string &name, const std::string &value)
{
    headers[name] = value;
}

std::string Response::getResponse() const
{
    // If headers haven't been sent yet, send them now
    if (!headersSent)
    {
        const_cast<Response *>(this)->sendHeaders();
    }

    // Combine headers and body
    return responseStream.str() + bodyStream.str();
}

void Response::sendHeaders()
{
    if (!headersSent)
    {
        // Get the current body content length
        size_t bodyLength = bodyStream.str().length();

        responseStream << "HTTP/1.1 " << status << "\r\n";

        // Add charset=utf-8 for text-based content types
        std::string fullContentType = contentType;
        if (contentType.find("text/") == 0 || contentType.find("application/json") == 0 || contentType.find("application/xml") == 0)
        {
            if (contentType.find("charset=") == std::string::npos)
            {
                fullContentType += "; charset=utf-8";
            }
        }

        responseStream << "Content-Type: " << fullContentType << "\r\n";
        responseStream << "Content-Length: " << bodyLength << "\r\n";

        // Add custom headers
        for (const auto &header : headers)
        {
            responseStream << header.first << ": " << header.second << "\r\n";
        }

        responseStream << "Connection: close\r\n\r\n";
        headersSent = true;
    }
}
