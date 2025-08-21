//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

static int callback(void *data, int argc, char **argv, char **azColName) {
    printf("%s: ", (const char*)data);
    for (int i = 0; i < argc; i++) {
        printf("%s = %s ", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void query_books(sqlite3 *db) {
    char *err_msg = 0;
    char sql[256];
    char title[100];
    
    printf("What book title are you searching for? ");
    fgets(title, sizeof(title), stdin);
    
    // Remove newline character from the input title
    title[strcspn(title, "\n")] = 0;

    snprintf(sql, sizeof(sql), "SELECT * FROM Books WHERE title LIKE '%%%s%%';", title);

    printf("Executing query: %s\n", sql);
    int rc = sqlite3_exec(db, sql, callback, (void*)"Query Result:", &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Query executed successfully.\n");
    }
}

int main(int argc, char* argv[]) {
    sqlite3 *db;
    int rc;

    rc = sqlite3_open("library.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    } else {
        fprintf(stderr, "Opened database successfully.\n");
    }

    // Assuming Books table already exists
    query_books(db);

    sqlite3_close(db);
    return 0;
}