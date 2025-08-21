//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define SQL_MAX 512

void db_error_handler(int rc, sqlite3 *db) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQLite Error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }
}

void execute_sql(sqlite3 *db, const char *sql) {
    char *err_msg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    db_error_handler(rc, db);
    if (err_msg) {
        sqlite3_free(err_msg);
    }
}

void create_table(sqlite3 *db) {
    const char *create_table_sql =
        "CREATE TABLE IF NOT EXISTS Mystics("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "Author TEXT NOT NULL,"
        "Message TEXT NOT NULL);";
    execute_sql(db, create_table_sql);
}

void insert_data(sqlite3 *db, const char *author, const char *message) {
    char sql[SQL_MAX];
    snprintf(sql, SQL_MAX, "INSERT INTO Mystics (Author, Message) VALUES ('%s', '%s');", author, message);
    execute_sql(db, sql);
}

void query_data(sqlite3 *db, const char *author) {
    char sql[SQL_MAX];
    snprintf(sql, SQL_MAX, "SELECT * FROM Mystics WHERE Author='%s';", author);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    db_error_handler(rc, db);
    
    printf("Messages by %s:\n", author);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("ID: %d, Message: %s\n", sqlite3_column_int(stmt, 0), sqlite3_column_text(stmt, 2));
    }
    sqlite3_finalize(stmt);
}

void display_all(sqlite3 *db) {
    const char *sql = "SELECT * FROM Mystics;";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    db_error_handler(rc, db);
    
    printf("All Messages:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("ID: %d, Author: %s, Message: %s\n", sqlite3_column_int(stmt, 0), sqlite3_column_text(stmt, 1), sqlite3_column_text(stmt, 2));
    }
    sqlite3_finalize(stmt);
}

int main(void) {
    sqlite3 *db;
    int rc = sqlite3_open("mystics.db", &db);
    db_error_handler(rc, db);
    
    create_table(db);
    
    insert_data(db, "Aesop", "Wisdom is the reward you get for a lifetime of listening when you'd have preferred to talk.");
    insert_data(db, "Confucius", "Real knowledge is to know the extent of one's ignorance.");
    insert_data(db, "Sun Tzu", "In the midst of chaos, there is also opportunity.");
    insert_data(db, "Socrates", "I know that I am intelligent, because I know that I know nothing.");
    
    display_all(db);
    
    query_data(db, "Aesop");
    
    // Uncomment next line to insert an additional message
    // insert_data(db, "Plato", "The greatest wealth is to live content with little.");
    
    sqlite3_close(db);
    return 0;
}