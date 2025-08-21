//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

// Function declarations
int create_table(sqlite3 *db);
int insert_fruit(sqlite3 *db, const char *fruit_name, int fruit_quantity);
int query_fruits(sqlite3 *db);
void fizz_buzz_fruit(int quantity);

int main() {
    sqlite3 *db;
    char *err_msg = 0;

    // Open a database
    if (sqlite3_open("fruits.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create a table
    if (create_table(db) != SQLITE_OK) {
        fprintf(stderr, "Error creating table\n");
        sqlite3_close(db);
        return 1;
    }

    // Insert some fruits
    insert_fruit(db, "Apple", 10);
    insert_fruit(db, "Banana", 5);
    insert_fruit(db, "Cherry", 3);
    insert_fruit(db, "Durian", 0);
    insert_fruit(db, "Elderberry", 15);

    // Query the fruits
    if (query_fruits(db) != SQLITE_OK) {
        fprintf(stderr, "Error querying fruits\n");
        sqlite3_close(db);
        return 1;
    }

    // Close the database
    sqlite3_close(db);
    return 0;
}

int create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS Fruits(Id INTEGER PRIMARY KEY, Name TEXT, Quantity INTEGER);";
    char *err_msg = 0;

    return sqlite3_exec(db, sql, 0, 0, &err_msg);
}

int insert_fruit(sqlite3 *db, const char *fruit_name, int fruit_quantity) {
    char sql[200];
    sprintf(sql, "INSERT INTO Fruits(Name, Quantity) VALUES('%s', %d);", fruit_name, fruit_quantity);

    char *err_msg = 0;
    return sqlite3_exec(db, sql, 0, 0, &err_msg);
}

int query_fruits(sqlite3 *db) {
    const char *sql = "SELECT * FROM Fruits;";
    sqlite3_stmt *stmt;
    int rc;

    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    printf("Let's query our fruit stash...\n");

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        const char *fruit_name = (const char *)sqlite3_column_text(stmt, 1);
        int fruit_quantity = sqlite3_column_int(stmt, 2);

        printf("Fruit: %s | Quantity: %d ", fruit_name, fruit_quantity);
        fizz_buzz_fruit(fruit_quantity);
    }

    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Failed to execute statement: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
    return SQLITE_OK;
}

void fizz_buzz_fruit(int quantity) {
    if (quantity <= 0) {
        printf("...and a sad face 😢. No more fruit!\n");
    } else if (quantity % 3 == 0 && quantity % 5 == 0) {
        printf("...and a FizzBuzz! 🎉\n");
    } else if (quantity % 3 == 0) {
        printf("...and a Fizz! 🐝\n");
    } else if (quantity % 5 == 0) {
        printf("...and a Buzz! 🐝🐝\n");
    } else {
        printf("...and yummy fruit for all! 😋\n");
    }
}