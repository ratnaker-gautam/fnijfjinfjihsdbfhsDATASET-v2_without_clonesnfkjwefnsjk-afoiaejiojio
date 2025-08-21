//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A colorful cast of characters to populate our database
struct Character {
    char *name;
    int age;
    char *occupation;
};

// A lively array of characters
struct Character characters[] = {
    { "Sherlock Holmes", 45, "Detective" },
    { "Dr. John Watson", 42, "Doctor" },
    { "Professor Moriarty", 50, "Criminal Mastermind" },
    { "Irene Adler", 35, "Opera Singer" },
    { "Mycroft Holmes", 48, "Government Official" },
};

int main() {
    // Open the database, or create it if it doesn't exist
    sqlite3 *db;
    int rc = sqlite3_open("characters.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create a table to store our characters
    char *sql = "CREATE TABLE IF NOT EXISTS characters (name TEXT, age INTEGER, occupation TEXT)";
    rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error creating table: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Insert our characters into the database
    for (int i = 0; i < sizeof(characters) / sizeof(characters[0]); i++) {
        char *name = characters[i].name;
        int age = characters[i].age;
        char *occupation = characters[i].occupation;
        
        // Prepare the insert statement
        sqlite3_stmt *stmt;
        sql = "INSERT INTO characters (name, age, occupation) VALUES (?, ?, ?)";
        rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
        if (rc != SQLITE_OK) {
            fprintf(stderr, "Error preparing insert statement: %s\n", sqlite3_errmsg(db));
            sqlite3_close(db);
            return 1;
        }

        // Bind the values to the statement
        sqlite3_bind_text(stmt, 1, name, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, age);
        sqlite3_bind_text(stmt, 3, occupation, -1, SQLITE_TRANSIENT);

        // Execute the statement
        rc = sqlite3_step(stmt);
        if (rc != SQLITE_DONE) {
            fprintf(stderr, "Error executing insert statement: %s\n", sqlite3_errmsg(db));
            sqlite3_finalize(stmt);
            sqlite3_close(db);
            return 1;
        }

        // Finalize the statement
        sqlite3_finalize(stmt);
    }

    // Query the database for characters over 40
    sql = "SELECT * FROM characters WHERE age > 40";
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing query statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Step through the results
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        const char *name = sqlite3_column_text(stmt, 0);
        int age = sqlite3_column_int(stmt, 1);
        const char *occupation = sqlite3_column_text(stmt, 2);

        // Print the character's information
        printf("%s, %d, %s\n", name, age, occupation);
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}