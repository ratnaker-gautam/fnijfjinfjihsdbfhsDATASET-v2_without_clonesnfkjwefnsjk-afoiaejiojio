//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

void display_error(char *message, sqlite3 *db) {
    fprintf(stderr, "Error: %s: %s\n", message, sqlite3_errmsg(db));
    sqlite3_close(db);
    exit(EXIT_FAILURE);
}

void just_breathe() {
    printf("\nA tale of woe in a digital embrace.\n");
    printf("As Romeo seeks, for Juliet’s name he must trace.\n\n");
    printf("Enter her name, if love be true,\n");
}

void query_love(sqlite3 *db, const char *name) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM lovers WHERE name = ?;";
    int rc;

    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        display_error("Failed to fetch lovers", db);
    }

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("Ah, dear %s, our love was engraved in history.\n",
               sqlite3_column_text(stmt, 1));
        printf("The hidden verses of our tale shall sting like a bee.\n");
        printf("Age: %i\n", sqlite3_column_int(stmt, 2));
        printf("Twine of hearts: %s\n", sqlite3_column_text(stmt, 3));
        printf("Yearning for thee, till our last breath shall flee.\n");
    }

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        display_error("Error in finalizing statement", db);
    }

    sqlite3_finalize(stmt);
}

int main(int argc, char *argv[]) {
    sqlite3 *db;
    char *err_message = 0;

    int rc = sqlite3_open("love_story.db", &db);
    if (rc) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    just_breathe();

    char name[100];
    printf("Type Juliet's name, dear Romeo: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character

    query_love(db, name);

    printf("\nIn the depths of love, true mysteries intertwine,\n");
    printf("Though fate may conspire, our hearts shall ever shine.\n");

    if (sqlite3_close(db) != SQLITE_OK) {
        display_error("Cannot close database", db);
    }

    return 0;
}