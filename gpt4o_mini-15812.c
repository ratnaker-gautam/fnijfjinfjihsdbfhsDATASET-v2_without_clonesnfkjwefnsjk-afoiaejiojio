//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Dennis Ritchie
#include <stdio.h>
#include <sqlite3.h>
#include <stdlib.h>
#include <string.h>

#define DATABASE_NAME "test.db"

void print_error(int rc, sqlite3 *db) {
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    }
}

void create_table(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Users(Id INTEGER PRIMARY KEY, Name TEXT NOT NULL);";

    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    print_error(rc, db);
    sqlite3_free(err_msg);
}

void insert_data(sqlite3 *db, const char *name) {
    char *err_msg = 0;
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO Users (Name) VALUES ('%s');", name);

    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    print_error(rc, db);
    sqlite3_free(err_msg);
}

void query_data(sqlite3 *db) {
    const char *sql = "SELECT * from Users;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    print_error(rc, db);

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        printf("User Id: %d, Name: %s\n", id, name);
    }

    sqlite3_finalize(stmt);
}

int main(void) {
    sqlite3 *db;

    int rc = sqlite3_open(DATABASE_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    create_table(db);
    
    char name[100];
    char choice;
    
    do {
        printf("Enter a name to insert into the Users table: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = 0; // Remove newline character
        insert_data(db, name);

        printf("Would you like to insert another name? (y/n): ");
        choice = getchar();
        getchar(); // Consume the newline character after getchar()
    } while (choice == 'y' || choice == 'Y');

    printf("\nCurrent Users in the database:\n");
    query_data(db);

    sqlite3_close(db);
    return EXIT_SUCCESS;
}