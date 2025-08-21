//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Structure to hold our surprise data
typedef struct {
    int id;
    const char* name;
    int age;
} Person;

// Callback function to handle the query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    // Cast the data to Person structure
    Person *person = (Person *)data;

    // Surprise! Display the retrieved data
    printf("ID: %s, Name: %s, Age: %s\n", argv[0], argv[1], argv[2]);
    person->id = atoi(argv[0]);
    person->name = argv[1];
    person->age = atoi(argv[2]);

    return 0;
}

// Function to execute a given SQL statement
void executeSQL(sqlite3 *db, const char *sql, void *data) {
    char *errMsg = 0;

    // Surprise! Handle SQL execution
    if (sqlite3_exec(db, sql, callback, data, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

// Function to create and populate a surprise database
void createDatabase(const char* dbName) {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    // Open database
    rc = sqlite3_open(dbName, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    }

    // Create a surprise table for our data
    const char *createTableSQL = "CREATE TABLE PEOPLE(" \
                                  "ID INT PRIMARY KEY NOT NULL," \
                                  "NAME TEXT NOT NULL," \
                                  "AGE INT NOT NULL);";
    executeSQL(db, createTableSQL, NULL);

    // Insert surprise records
    const char *insertRecordsSQL = "INSERT INTO PEOPLE (ID, NAME, AGE) " \
                                   "VALUES (1, 'Alice', 30), " \
                                   "(2, 'Bob', 25), " \
                                   "(3, 'Charlie', 35);";
    executeSQL(db, insertRecordsSQL, NULL);

    // Close the database
    sqlite3_close(db);
}

// Function to query and display surprise records
void queryDatabase(const char* dbName) {
    sqlite3 *db;
    char *errMsg = 0;

    // Open database
    if (sqlite3_open(dbName, &db) == SQLITE_OK) {
        const char *selectSQL = "SELECT * FROM PEOPLE;";
        Person person;
        
        printf("Surprises from our database:\n");
        executeSQL(db, selectSQL, &person);
        
        // Close the database and say goodbye
        sqlite3_close(db);
    } else {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    }
}

int main() {
    const char *dbName = "surprise.db";

    // Create database and add data
    createDatabase(dbName);

    // Now, let's query the database for some surprises!
    queryDatabase(dbName);

    return 0;
}