//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

void queryDatabase(sqlite3 *db, const char *query) {
    sqlite3_stmt *stmt;
    int rc;
    
    // Prepare the SQL statement
    rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }
    
    // Execute and iterate through results
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        const unsigned char *title = sqlite3_column_text(stmt, 0);
        const unsigned char *author = sqlite3_column_text(stmt, 1);
        int year = sqlite3_column_int(stmt, 2);
        
        printf("Book Title: %s\n", title);
        printf("Author: %s\n", author);
        printf("Year: %d\n\n", year);
    }
    
    // Finalize the statement to release resources
    sqlite3_finalize(stmt);
}

int main() {
    sqlite3 *db;
    char *errMsg = 0;

    // A tale of two lovers, we open a database of their stories
    if (sqlite3_open("romeo_juliet.db", &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    
    // Our queries invoke the spirits of the past
    const char *createTable = "CREATE TABLE IF NOT EXISTS Books ("
                               "Title TEXT NOT NULL, "
                               "Author TEXT NOT NULL, "
                               "Year INTEGER NOT NULL);";
    
    // Behold! We create a table named Books
    if (sqlite3_exec(db, createTable, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
    
    // Verily, we insert the tales of Romeo and Juliet into the Books
    const char *insertBooks = "INSERT INTO Books (Title, Author, Year) VALUES "
                              "('Romeo and Juliet', 'William Shakespeare', 1597);";
    
    if (sqlite3_exec(db, insertBooks, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
    
    const char *insertMoreBooks = "INSERT INTO Books (Title, Author, Year) VALUES "
                                   "('Pyramus and Thisbe', 'Ovid', 8);";
    
    if (sqlite3_exec(db, insertMoreBooks, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
    
    const char *insertMoreBooks2 = "INSERT INTO Books (Title, Author, Year) VALUES "
                                    "('The Fault in Our Stars', 'John Green', 2012);";
    
    if (sqlite3_exec(db, insertMoreBooks2, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
    
    // We will now summon the lovers’ tales to the light
    printf("A gathering of all lamentations and tales of love, we beseech thee:\n\n");
    const char *selectAllBooks = "SELECT Title, Author, Year FROM Books;";
    queryDatabase(db, selectAllBooks);
    
    // As the curtain falls, we close the database
    sqlite3_close(db);
    return 0;
}