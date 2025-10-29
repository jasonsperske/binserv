#pragma once

#include <sqlite3.h>
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <fstream>
#include <sstream>

struct BlogPost
{
    int id;
    std::string title;
    std::string content;
    std::string author;
    std::string createdAt;
    std::string updatedAt;
};

class DatabaseManager
{
private:
    sqlite3 *db;
    std::string dbPath;
    bool isConnected;

public:
    DatabaseManager(const std::string &databasePath = "blog.db");
    ~DatabaseManager();

    bool connect();
    void disconnect();
    bool isConnectedToDatabase() const;

    // Database setup
    bool setupDatabase();
    bool executeSQLFile(const std::string &sqlFilePath);

    // Blog post operations
    std::vector<BlogPost> getAllBlogPosts();
    BlogPost getBlogPostById(int id);
    bool createBlogPost(const std::string &title, const std::string &content, const std::string &author);
    bool updateBlogPost(int id, const std::string &title, const std::string &content);
    bool deleteBlogPost(int id);

private:
    bool executeSQL(const std::string &sql);
    static int getAllPostsCallback(void *data, int argc, char **argv, char **azColName);
    static int getSinglePostCallback(void *data, int argc, char **argv, char **azColName);
};