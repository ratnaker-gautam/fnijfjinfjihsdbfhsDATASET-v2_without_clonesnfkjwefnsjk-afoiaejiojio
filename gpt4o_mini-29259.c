//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function declarations
int create_table(sqlite3 *db);
int insert_book(sqlite3 *db, const char *title, const char *author);
int fetch_books(sqlite3 *db);
void close_db(sqlite3 *db);

int main() {
    // The magical tome of our library database
    sqlite3 *db;
    int rc = sqlite3_open("library.db", &db);

    if (rc) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    } else {
        fprintf(stderr, "Opened database successfully\n");
    }

    // Create the books table if it doesn't exist
    create_table(db);

    // Insert some sample books into our mystical library
    insert_book(db, "1984", "George Orwell");
    insert_book(db, "Brave New World", "Aldous Huxley");
    insert_book(db, "Fahrenheit 451", "Ray Bradbury");
    insert_book(db, "The Hitchhiker's Guide to the Galaxy", "Douglas Adams");

    // Fetch and display all books in the library
    fetch_books(db);

    // Close the magical tome of knowledge
    close_db(db);
    return EXIT_SUCCESS;
}

// Function to create the books table
int create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS books (" \
                      "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                      "title TEXT NOT NULL," \
                      "author TEXT NOT NULL);";
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return rc;
    } else {
        fprintf(stdout, "Table created successfully\n");
    }
    return SQLITE_OK;
}

// Function to insert a book into the database
int insert_book(sqlite3 *db, const char *title, const char *author) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO books (title, author) VALUES (?, ?);";

    // Preparing the SQL statement
    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    // Binding parameters
    sqlite3_bind_text(stmt, 1, title, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, author, -1, SQLITE_STATIC);

    // Execute the SQL statement
    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Error inserting book: %s\n", sqlite3_errmsg(db));
    } else {
        fprintf(stdout, "Inserted book: '%s' by '%s'\n", title, author);
    }

    // Finalize the statement to release resources
    sqlite3_finalize(stmt);
    return rc;
}

// Function to fetch and display all books from the database
int fetch_books(sqlite3 *db) {
    const char *sql = "SELECT * FROM books;";
    sqlite3_stmt *stmt;

    // Preparing the SQL statement
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch books: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    // Display the results
    printf("\n=== List of Books in the Library ===\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *book_title = sqlite3_column_text(stmt, 1);
        const unsigned char *book_author = sqlite3_column_text(stmt, 2);

        printf("ID: %d, Title: %s, Author: %s\n", id, book_title, book_author);
    }

    // Finalize the statement
    sqlite3_finalize(stmt);
    return SQLITE_OK;
}

// Function to close the database connection
void close_db(sqlite3 *db) {
    sqlite3_close(db);
    fprintf(stderr, "Database connection closed\n");
}