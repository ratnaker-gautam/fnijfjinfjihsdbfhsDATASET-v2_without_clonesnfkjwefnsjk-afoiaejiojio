//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50

typedef struct {
    int id;
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
} Book;

static int callback(void *data, int argc, char **argv, char **azColName) {
    int i;
    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void add_book(sqlite3 *db, const char *title, const char *author) {
    sqlite3_stmt *stmt;
    char sql[100];

    snprintf(sql, sizeof(sql), "INSERT INTO books(title, author) VALUES('%s', '%s')", title, author);

    sqlite3_exec(db, sql, callback, NULL, NULL);
}

void remove_book(sqlite3 *db, int id) {
    sqlite3_stmt *stmt;
    char sql[50];

    snprintf(sql, sizeof(sql), "DELETE FROM books WHERE id=%d", id);

    sqlite3_exec(db, sql, callback, NULL, NULL);
}

void search_books(sqlite3 *db, const char *query) {
    sqlite3_stmt *stmt;
    char sql[200];

    snprintf(sql, sizeof(sql), "SELECT * FROM books WHERE title LIKE '%s%' OR author LIKE '%s%'", query, query);

    sqlite3_exec(db, sql, callback, NULL, NULL);
}

int main() {
    sqlite3 *db;
    int rc;
    char *zErrMsg = 0;
    int id;
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];

    rc = sqlite3_open("library.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table if it doesn't exist
    char create_table_sql[100] = "CREATE TABLE IF NOT EXISTS books(" \
                                 "id INTEGER PRIMARY KEY," \
                                 "title TEXT NOT NULL," \
                                 "author TEXT NOT NULL);";

    sqlite3_exec(db, create_table_sql, callback, NULL, NULL);

    // Add some books
    add_book(db, "The Great Gatsby", "F. Scott Fitzgerald");
    add_book(db, "To Kill a Mockingbird", "Harper Lee");
    add_book(db, "Pride and Prejudice", "Jane Austen");

    // Remove a book by ID
    id = 1;
    remove_book(db, id);

    // Search for books by title or author
    search_books(db, "prejudice");

    sqlite3_close(db);

    return 0;
}