//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

#define MAX_QUERY 256

// Structure to hold resource information
typedef struct {
    char name[50];
    int quantity;
} Resource;

// Function to execute a query and print results
void execute_query(sqlite3 *db, const char *query) {
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to execute query: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("Query Results:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *name = (const char *)sqlite3_column_text(stmt, 0);
        int quantity = sqlite3_column_int(stmt, 1);
        
        printf("Resource: %s, Quantity: %d\n", name, quantity);
    }

    sqlite3_finalize(stmt);
}

// Function to initialize the database
void setup_database(sqlite3 **db) {
    const char *sql_create_table = 
        "CREATE TABLE IF NOT EXISTS resources ("
        "name TEXT NOT NULL, "
        "quantity INTEGER NOT NULL);";

    char *err_msg;
    int rc = sqlite3_open("post_apocalypse.db", db);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(*db));
        exit(1);
    }

    rc = sqlite3_exec(*db, sql_create_table, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        exit(1);
    }
}

// Function to insert dummy data into the database
void insert_dummy_data(sqlite3 *db) {
    const char *sql_insert = 
        "INSERT INTO resources (name, quantity) VALUES "
        "('Canned Beans', 25), "
        "('Bottled Water', 100), "
        "('First Aid Kit', 5), "
        "('Rations', 15);";

    char *err_msg;
    int rc = sqlite3_exec(db, sql_insert, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Entry point of the program
int main() {
    sqlite3 *db;
    setup_database(&db);
    insert_dummy_data(db);
    
    char input[MAX_QUERY];
    printf("Survivor, you are in the wasteland! Query the resources left for you.\n");
    
    while (1) {
        printf("Enter a query for resources (or type 'exit' to quit): ");
        fgets(input, MAX_QUERY, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Ensure the query is a basic SELECT
        char query[MAX_QUERY];
        snprintf(query, sizeof(query), "SELECT name, quantity FROM resources WHERE name LIKE '%%%s%%';", input);
        
        execute_query(db, query);
    }

    sqlite3_close(db);
    printf("Goodbye, survivor. May the resources be ever in your favor.\n");
    return 0;
}