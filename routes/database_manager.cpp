#include "database_manager.h"
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>

DatabaseManager::DatabaseManager(const std::string &databasePath)
    : db(nullptr), dbPath(databasePath), isConnected(false)
{
}

DatabaseManager::~DatabaseManager()
{
    disconnect();
}

bool DatabaseManager::connect()
{
    int rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc)
    {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    isConnected = true;
    return true;
}

void DatabaseManager::disconnect()
{
    if (db)
    {
        sqlite3_close(db);
        db = nullptr;
        isConnected = false;
    }
}

bool DatabaseManager::isConnectedToDatabase() const
{
    return isConnected && db != nullptr;
}

bool DatabaseManager::setupDatabase()
{
    if (!isConnectedToDatabase())
    {
        return false;
    }

    // Create the blogPosts table
    std::string createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS blogPosts (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            content TEXT NOT NULL,
            author TEXT NOT NULL DEFAULT 'Anonymous',
            createdAt DATETIME DEFAULT CURRENT_TIMESTAMP,
            updatedAt DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";

    if (!executeSQL(createTableSQL))
    {
        return false;
    }

    // Check if we have any posts, if not insert sample data
    std::string countSQL = "SELECT COUNT(*) FROM blogPosts;";
    char *errMsg = 0;
    int count = 0;

    int rc = sqlite3_exec(db, countSQL.c_str(), [](void *data, int argc, char **argv, char **azColName) -> int
                          {
        (void)azColName; // Suppress unused parameter warning
        if (argc > 0 && argv[0]) {
            int* count = static_cast<int*>(data);
            *count = std::atoi(argv[0]);
        }
        return 0; }, &count, &errMsg);

    if (rc != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    // If no posts exist, insert sample data
    if (count == 0)
    {
        struct SamplePost
        {
            std::string title;
            std::string content;
            std::string author;
        };

        std::vector<SamplePost> samplePosts = {
            {"Getting Started with C++", "C++ is a powerful programming language that offers both high-level and low-level programming capabilities. In this post, we'll explore the basics of C++ programming and how to get started with your first program.", "John Doe"},
            {"Network Programming Basics", "Network programming involves creating applications that can communicate over a network. This post covers the fundamentals of socket programming and how to build network applications.", "Jane Smith"},
            {"Modular Architecture Design", "Modular architecture is a design approach that breaks down complex systems into smaller, manageable modules. Learn how to design scalable and maintainable software architectures.", "Bob Johnson"},
            {"Database Integration with SQLite", "SQLite is a lightweight, serverless database engine that's perfect for embedded applications. This post shows how to integrate SQLite into your C++ applications.", "Alice Brown"},
            {"HTTP Server Implementation", "Building an HTTP server from scratch teaches you a lot about network protocols and web technologies. This post walks through the implementation of a basic HTTP server.", "Charlie Wilson"}};

        for (const auto &sample : samplePosts)
        {
            if (!createBlogPost(sample.title, sample.content, sample.author))
            {
                return false;
            }
        }
    }

    return true;
}

bool DatabaseManager::executeSQLFile(const std::string &sqlFilePath)
{
    std::ifstream file(sqlFilePath);
    if (!file.is_open())
    {
        std::cerr << "Could not open SQL file: " << sqlFilePath << std::endl;
        return false;
    }

    std::string sql;
    std::string line;
    while (std::getline(file, line))
    {
        // Skip comments and empty lines
        if (line.empty() || line.find("--") == 0)
        {
            continue;
        }
        sql += line + " ";
    }
    file.close();

    // Split by semicolon and execute each statement
    std::istringstream iss(sql);
    std::string statement;
    while (std::getline(iss, statement, ';'))
    {
        // Trim whitespace
        statement.erase(0, statement.find_first_not_of(" \t\r\n"));
        statement.erase(statement.find_last_not_of(" \t\r\n") + 1);

        if (!statement.empty())
        {
            if (!executeSQL(statement))
            {
                return false;
            }
        }
    }

    return true;
}

std::vector<BlogPost> DatabaseManager::getAllBlogPosts()
{
    std::vector<BlogPost> posts;

    if (!isConnectedToDatabase())
    {
        return posts;
    }

    std::string sql = "SELECT id, title, content, author, createdAt, updatedAt FROM blogPosts ORDER BY createdAt DESC";

    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql.c_str(), getAllPostsCallback, &posts, &errMsg);

    if (rc != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

    return posts;
}

BlogPost DatabaseManager::getBlogPostById(int id)
{
    BlogPost post = {0, "", "", "", "", ""};

    if (!isConnectedToDatabase())
    {
        return post;
    }

    std::string sql = "SELECT id, title, content, author, createdAt, updatedAt FROM blogPosts WHERE id = " + std::to_string(id);

    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql.c_str(), getSinglePostCallback, &post, &errMsg);

    if (rc != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

    return post;
}

bool DatabaseManager::createBlogPost(const std::string &title, const std::string &content, const std::string &author)
{
    if (!isConnectedToDatabase())
    {
        return false;
    }

    // Use parameterized query to prevent SQL injection
    sqlite3_stmt *stmt;
    std::string sql = "INSERT INTO blogPosts (title, content, author) VALUES (?, ?, ?)";

    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK)
    {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, title.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, content.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, author.c_str(), -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

bool DatabaseManager::updateBlogPost(int id, const std::string &title, const std::string &content)
{
    if (!isConnectedToDatabase())
    {
        return false;
    }

    sqlite3_stmt *stmt;
    std::string sql = "UPDATE blogPosts SET title = ?, content = ?, updatedAt = CURRENT_TIMESTAMP WHERE id = ?";

    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK)
    {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, title.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, content.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, id);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

bool DatabaseManager::deleteBlogPost(int id)
{
    if (!isConnectedToDatabase())
    {
        return false;
    }

    sqlite3_stmt *stmt;
    std::string sql = "DELETE FROM blogPosts WHERE id = ?";

    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK)
    {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

bool DatabaseManager::executeSQL(const std::string &sql)
{
    if (!isConnectedToDatabase())
    {
        return false;
    }

    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK)
    {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

int DatabaseManager::getAllPostsCallback(void *data, int argc, char **argv, char **azColName)
{
    (void)azColName; // Suppress unused parameter warning
    if (argc == 6)
    {
        std::vector<BlogPost> *posts = static_cast<std::vector<BlogPost> *>(data);
        BlogPost post;
        post.id = std::atoi(argv[0]);
        post.title = argv[1] ? argv[1] : "";
        post.content = argv[2] ? argv[2] : "";
        post.author = argv[3] ? argv[3] : "";
        post.createdAt = argv[4] ? argv[4] : "";
        post.updatedAt = argv[5] ? argv[5] : "";
        posts->push_back(post);
    }
    return 0;
}

int DatabaseManager::getSinglePostCallback(void *data, int argc, char **argv, char **azColName)
{
    (void)azColName; // Suppress unused parameter warning
    if (argc == 6)
    {
        BlogPost *post = static_cast<BlogPost *>(data);
        post->id = std::atoi(argv[0]);
        post->title = argv[1] ? argv[1] : "";
        post->content = argv[2] ? argv[2] : "";
        post->author = argv[3] ? argv[3] : "";
        post->createdAt = argv[4] ? argv[4] : "";
        post->updatedAt = argv[5] ? argv[5] : "";
    }
    return 0;
}