//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function to print error messages from SQLite
void callback(void *data, int argc, char **argv, char **azColName) {
    int i;
    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
}

int main(void) {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    // Open a new database file in write mode
    rc = sqlite3_open("transactions.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create a new table named "transactions" with columns "id", "amount", and "date"
    const char *create_table = "CREATE TABLE transactions ("
                               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                               "amount REAL,"
                               "date TEXT)";
    rc = sqlite3_exec(db, create_table, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    }

    // Insert some transactions into the table
    const char *insert_transaction = "INSERT INTO transactions (amount, date) VALUES (12.50, '2023-03-01')";
    rc = sqlite3_exec(db, insert_transaction, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    }

    // Query transactions with an amount greater than 10.00
    const char *select_query = "SELECT id, amount, date FROM transactions WHERE amount > 10.00";
    rc = sqlite3_exec(db, select_query, callback, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    }

    // Close the database connection
    sqlite3_close(db);

    return 0;
}