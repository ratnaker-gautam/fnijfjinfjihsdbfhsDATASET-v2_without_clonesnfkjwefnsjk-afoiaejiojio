//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function to handle SQLite errors
void check_sqlite_error(int rc, sqlite3 *db) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL Error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
}

// Function to create tables in the database
void create_tables(sqlite3 *db) {
    const char *sql_create_authors = 
        "CREATE TABLE IF NOT EXISTS authors ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT NOT NULL"
        ");";
    
    const char *sql_create_books = 
        "CREATE TABLE IF NOT EXISTS books ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "title TEXT NOT NULL, "
        "author_id INTEGER, "
        "FOREIGN KEY (author_id) REFERENCES authors (id)"
        ");";

    int rc = sqlite3_exec(db, sql_create_authors, 0, 0, 0);
    check_sqlite_error(rc, db);

    rc = sqlite3_exec(db, sql_create_books, 0, 0, 0);
    check_sqlite_error(rc, db);

    printf("Tables created successfully.\n");
}

// Function to insert sample data into the database
void insert_sample_data(sqlite3 *db) {
    const char *sql_insert_authors = 
        "INSERT INTO authors (name) VALUES "
        "('George Orwell'), "
        "('J.K. Rowling'), "
        "('J.R.R. Tolkien'), "
        "('Agatha Christie');";
    
    const char *sql_insert_books = 
        "INSERT INTO books (title, author_id) VALUES "
        "('1984', 1), "
        "('Animal Farm', 1), "
        "('Harry Potter and the Sorcerer''s Stone', 2), "
        "('The Hobbit', 3), "
        "('The Lord of the Rings', 3), "
        "('Murder on the Orient Express', 4);";

    int rc = sqlite3_exec(db, sql_insert_authors, 0, 0, 0);
    check_sqlite_error(rc, db);
    
    rc = sqlite3_exec(db, sql_insert_books, 0, 0, 0);
    check_sqlite_error(rc, db);

    printf("Sample data inserted successfully.\n");
}

// Function to query and display books and their authors
void query_books_with_authors(sqlite3 *db) {
    const char *sql_query = 
        "SELECT books.title, authors.name "
        "FROM books "
        "JOIN authors ON books.author_id = authors.id;";

    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql_query, -1, &stmt, 0);
    check_sqlite_error(rc, db);

    printf("\nBooks and Authors:\n");
    printf("-------------------\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *title = (const char *)sqlite3_column_text(stmt, 0);
        const char *author_name = (const char *)sqlite3_column_text(stmt, 1);
        printf("Book: %s, Author: %s\n", title, author_name);
    }

    sqlite3_finalize(stmt);
}

// Main function to execute the program
int main() {
    sqlite3 *db;
    int rc = sqlite3_open("bookstore.db", &db);
    check_sqlite_error(rc, db);

    create_tables(db);
    insert_sample_data(db);
    query_books_with_authors(db);

    sqlite3_close(db);
    return 0;
}