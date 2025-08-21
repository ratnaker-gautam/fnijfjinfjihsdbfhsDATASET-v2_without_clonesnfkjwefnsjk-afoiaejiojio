//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function to execute SQL statement and handle errors
int execute_sql(sqlite3 *db, const char *sql) {
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    
    if (rc != SQLITE_OK) {
        printf("SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return rc;
    } 
    return SQLITE_OK;
}

// Function to print query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS BOOKS("  \
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT," \
                      "TITLE TEXT NOT NULL," \
                      "AUTHOR TEXT NOT NULL," \
                      "YEAR INT NOT NULL);";
    
    execute_sql(db, sql);
}

void insert_book(sqlite3 *db, const char *title, const char *author, int year) {
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO BOOKS (TITLE, AUTHOR, YEAR) VALUES ('%s', '%s', %d);",
             title, author, year);
    execute_sql(db, sql);
}

void query_books(sqlite3 *db) {
    const char *sql = "SELECT * FROM BOOKS;";
    printf("Books in the database:\n");
    execute_sql(db, sql);
}

void delete_book(sqlite3 *db, int id) {
    char sql[256];
    snprintf(sql, sizeof(sql), "DELETE FROM BOOKS WHERE ID = %d;", id);
    execute_sql(db, sql);
}

void update_book_year(sqlite3 *db, int id, int new_year) {
    char sql[256];
    snprintf(sql, sizeof(sql), "UPDATE BOOKS SET YEAR = %d WHERE ID = %d;", new_year, id);
    execute_sql(db, sql);
}

int main(int argc, char* argv[]) {
    sqlite3 *db;
    int exit = sqlite3_open("books.db", &db);

    if (exit) {
        fprintf(stderr, "Error open DB: %s\n", sqlite3_errmsg(db));
        return 1;
    } else {
        printf("Database created/opened successfully!\n");
    }

    create_table(db);
    insert_book(db, "The Great Gatsby", "F. Scott Fitzgerald", 1925);
    insert_book(db, "1984", "George Orwell", 1949);
    insert_book(db, "To Kill a Mockingbird", "Harper Lee", 1960);
    
    query_books(db);

    printf("Updating the year of '1984'...\n");
    update_book_year(db, 2, 2023);  // Assuming ID 2 corresponds to '1984'
    
    printf("After updating:\n");
    query_books(db);

    printf("Deleting 'The Great Gatsby'...\n");
    delete_book(db, 1);  // Assuming ID 1 corresponds to 'The Great Gatsby'
    
    printf("After deletion:\n");
    query_books(db);

    sqlite3_close(db);
    return 0;
}