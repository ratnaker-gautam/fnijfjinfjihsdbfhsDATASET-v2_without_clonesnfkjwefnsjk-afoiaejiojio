//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: complete
#include <stdlib.h>
#include <stdio.h>
#include <sqlite3.h>

// Database connection and statement handles
sqlite3 *db;
sqlite3_stmt *statement;

// Prepare and execute a query
int execute_query(const char *query) {
    // Prepare the statement
    int rc = sqlite3_prepare(db, query, -1, &statement, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    // Execute the statement
    rc = sqlite3_step(statement);
    if (rc == SQLITE_DONE) {
        printf("Query executed successfully\n");
        return 0;
    } else if (rc == SQLITE_ROW) {
        // Process the results
        int num_cols = sqlite3_column_count(statement);
        for (int i = 0; i < num_cols; i++) {
            printf("%s = %s\n", sqlite3_column_name(statement, i), sqlite3_column_text(statement, i));
        }
        return 0;
    } else {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    // Finalize the statement
    sqlite3_finalize(statement);
}

int main() {
    // Open the database
    const char *database_file = "my_database.db";
    int rc = sqlite3_open(database_file, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Execute a query to create a table
    const char *create_table_query = "CREATE TABLE IF NOT EXISTS people (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)";
    execute_query(create_table_query);

    // Execute a query to insert data into the table
    const char *insert_query = "INSERT INTO people (name, age) VALUES ('John Doe', 30)";
    execute_query(insert_query);

    // Execute a query to retrieve data from the table
    const char *select_query = "SELECT * FROM people";
    execute_query(select_query);

    // Close the database
    sqlite3_close(db);
    return EXIT_SUCCESS;
}