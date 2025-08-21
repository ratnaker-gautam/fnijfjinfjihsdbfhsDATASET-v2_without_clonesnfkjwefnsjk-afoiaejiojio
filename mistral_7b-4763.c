//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 100
#define MAX_QUERY_LENGTH 255

void sanitize_string(char *input, int length) {
    int i, j;
    for (i = 0; i < length; i++) {
        if (isalnum(input[i]) || input[i] == ' ' || input[i] == '\'' || input[i] == '\\' || input[i] == ',' || input[i] == ';') {
            continue;
        } else {
            for (j = i; j < length; j++) {
                input[j] = input[j + 1];
            }
            length--;
            i--;
        }
    }
}

bool execute_query(sqlite3 *db, char *query) {
    sqlite3_stmt *statement;
    int rc;

    rc = sqlite3_prepare_v2(db, query, -1, &statement, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing query: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(statement);
        return false;
    }

    rc = sqlite3_step(statement);

    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Error executing query: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(statement);
        return false;
    }

    sqlite3_finalize(statement);
    return true;
}

int main() {
    sqlite3 *db;
    char input[MAX_INPUT_LENGTH], query[MAX_QUERY_LENGTH];
    int rc;

    rc = sqlite3_open("example.db", &db);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    printf("Enter your query: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    sanitize_string(input, strlen(input));

    snprintf(query, MAX_QUERY_LENGTH, "SELECT * FROM users WHERE name = '%s';", input);

    if (!execute_query(db, query)) {
        fprintf(stderr, "Error executing query\n");
        sqlite3_close(db);
        return 1;
    }

    printf("Query executed successfully.\n");

    sqlite3_close(db);
    return 0;
}