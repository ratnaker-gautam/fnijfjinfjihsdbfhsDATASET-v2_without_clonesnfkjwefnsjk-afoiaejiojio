//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function declarations
void createTable(sqlite3 *db);
void insertData(sqlite3 *db);
void queryData(sqlite3 *db);
void deleteData(sqlite3 *db);
static int callback(void *data, int argc, char **argv, char **azColName);

// Main function
int main() {
    sqlite3 *db;
    char *err_msg = NULL;

    // Open a new database (or existing one)
    int rc = sqlite3_open("funny_database.db", &db);

    // Check if database opened successfully
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create a table for storing our humorous data
    createTable(db);

    // Insert some funny data
    insertData(db);

    // Query the funny data
    queryData(db);

    // Delete some data because it was just too funny
    deleteData(db);

    // Close the database
    sqlite3_close(db);
    return 0;
}

// Function to create a table
void createTable(sqlite3 *db) {
    char *err_msg = NULL;
    const char *sql = "CREATE TABLE IF NOT EXISTS JOKES("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "PUNCHLINE TEXT NOT NULL);";

    // Execute SQL statement
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to create table: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Table created successfully, and no one got hurt!\n");
    }
}

// Function to insert funny data
void insertData(sqlite3 *db) {
    char *err_msg = NULL;

    const char *sql = "INSERT INTO JOKES (PUNCHLINE) VALUES "
                      "('Why did the scarecrow win an award? Because he was outstanding in his field!');"
                      "INSERT INTO JOKES (PUNCHLINE) VALUES "
                      "('I told my computer I needed a break, and it froze!');"
                      "INSERT INTO JOKES (PUNCHLINE) VALUES "
                      "('Why don''t skeletons fight each other? They don''t have the guts!');";

    // Execute SQL statement
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to insert data: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Data inserted into the joketastic database, and no jokes were harmed!\n");
    }
}

// Function to query and display data
void queryData(sqlite3 *db) {
    const char *sql = "SELECT * FROM JOKES;";
    char *err_msg = 0;

    // Execute SQL statement
    int rc = sqlite3_exec(db, sql, callback, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to query data: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Queried the joketastic universe successfully!\n");
    }
}

// Callback function to format the results of the query
static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    return 0;
}

// Function to delete a joke
void deleteData(sqlite3 *db) {
    char *err_msg = NULL;
    const char *sql = "DELETE FROM JOKES WHERE ID = 1;"; // Let's delete the first joke!

    // Execute SQL statement
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to delete data: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("A joke has been deleted – but don't worry, we've got plenty!\n");
    }
}