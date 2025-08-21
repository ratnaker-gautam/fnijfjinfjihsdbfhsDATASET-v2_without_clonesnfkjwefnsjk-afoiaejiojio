//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

// Callback function to display results from the query
static int callback(void *data, int argc, char **argv, char **azColName) {
    int i;
    printf("%s: ", (const char*)data);
    for (i = 0; i < argc; i++) {
        printf("%s = %s ", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to execute a SQL query and handle errors
void execute_query(sqlite3 *db, const char *sql, const char *data) {
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, callback, (void*)data, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

int main() {
    sqlite3 *db;
    char *errMsg = 0;
    const char *sql;

    // Open database
    int rc = sqlite3_open("library.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    } else {
        fprintf(stderr, "Opened database successfully\n");
    }

    // Create table
    sql = "CREATE TABLE IF NOT EXISTS Books (" \
          "ID INTEGER PRIMARY KEY AUTOINCREMENT," \
          "Title TEXT NOT NULL," \
          "Author TEXT NOT NULL," \
          "PublicationYear INT NOT NULL," \
          "Genre TEXT NOT NULL);";

    execute_query(db, sql, "Table Creation");

    // Insert sample data
    sql = "INSERT INTO Books (Title, Author, PublicationYear, Genre) VALUES" \
          "('The Great Gatsby', 'F. Scott Fitzgerald', 1925, 'Fiction');" \
          "INSERT INTO Books (Title, Author, PublicationYear, Genre) VALUES" \
          "('1984', 'George Orwell', 1949, 'Dystopian');" \
          "INSERT INTO Books (Title, Author, PublicationYear, Genre) VALUES" \
          "('To Kill a Mockingbird', 'Harper Lee', 1960, 'Fiction');" \
          "INSERT INTO Books (Title, Author, PublicationYear, Genre) VALUES" \
          "('Brave New World', 'Aldous Huxley', 1932, 'Dystopian');" \
          "INSERT INTO Books (Title, Author, PublicationYear, Genre) VALUES" \
          "('Moby Dick', 'Herman Melville', 1851, 'Fiction');";

    char *multiSql = malloc(strlen(sql) + 1); // Malloc for multi SQL
    strcpy(multiSql, sql);
    execute_query(db, multiSql, "Data Insertion");

    // Query: Get all the books
    sql = "SELECT * FROM Books;";
    execute_query(db, sql, "Books List");

    // Query: Get books published after 1950
    sql = "SELECT * FROM Books WHERE PublicationYear > 1950;";
    execute_query(db, sql, "Books After 1950");

    // Query: Get books by Genre
    char genre[50];
    printf("Enter genre to search for: ");
    fgets(genre, 50, stdin);
    genre[strcspn(genre, "\n")] = 0;  // Remove newline character

    char query[256];
    snprintf(query, sizeof(query), "SELECT * FROM Books WHERE Genre='%s';", genre);
    execute_query(db, query, "Books by Genre");

    // Clean up
    free(multiSql);
    sqlite3_close(db);
    return 0;
}