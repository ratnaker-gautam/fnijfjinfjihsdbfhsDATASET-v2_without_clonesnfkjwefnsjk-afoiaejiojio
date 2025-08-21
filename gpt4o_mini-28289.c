//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Callback function to display query results
int display_results(void *data, int argc, char **argv, char **azColName) {
    printf("%s:\n", (const char *)data);
    for (int i = 0; i < argc; i++) {
        printf("   %s = %s\n", azColName[i] ? azColName[i] : "NULL", argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to execute a SQL statement
void execute_sql(sqlite3 *db, const char *sql, const char *data) {
    char *err_msg = 0;
    int rc = sqlite3_exec(db, sql, display_results, (void *)data, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Executed SQL: %s\n", sql);
    }
}

int main() {
    sqlite3 *db;
    int rc = sqlite3_open("test.db", &db); // Open database
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    } else {
        printf("Opened database successfully\n");
    }

    // Creating a table
    const char *create_table_sql = "CREATE TABLE IF NOT EXISTS Company("
                                    "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                                    "Name TEXT NOT NULL,"
                                    "Salary REAL NOT NULL);";
    execute_sql(db, create_table_sql, "Table creation");

    // Inserting data into the table
    const char *insert_data_sql = "INSERT INTO Company (Name, Salary) VALUES ('Alice', 70000),"
                                   "('Bob', 60000), ('Charlie', 80000);";
    execute_sql(db, insert_data_sql, "Data insertion");

    // Selecting data from the table
    const char *select_data_sql = "SELECT * FROM Company;";
    execute_sql(db, select_data_sql, "Select query");

    // Updating data in the table
    const char *update_data_sql = "UPDATE Company SET Salary = 75000 WHERE Name = 'Bob';";
    execute_sql(db, update_data_sql, "Data update");

    // Querying the updated table
    execute_sql(db, select_data_sql, "Select after update");

    // Deleting data from the table
    const char *delete_data_sql = "DELETE FROM Company WHERE Name = 'Charlie';";
    execute_sql(db, delete_data_sql, "Data deletion");

    // Final select to see remaining data
    execute_sql(db, select_data_sql, "Final Select");

    // Closing the database
    sqlite3_close(db);
    printf("Closed the database successfully\n");

    return 0; // Signaling successful execution
}