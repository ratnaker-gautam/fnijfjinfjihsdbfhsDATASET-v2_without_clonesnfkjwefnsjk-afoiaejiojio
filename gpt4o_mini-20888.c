//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: Donald Knuth
#include <stdio.h>
#include <sqlite3.h>
#include <stdlib.h>

/* Function prototypes */
void create_table(sqlite3 *db);
void insert_data(sqlite3 *db, const char *name, int age);
void query_data(sqlite3 *db);
static int callback(void *data, int argc, char **argv, char **azColName);

int main(int argc, char* argv[]) {
    sqlite3 *db;
    int rc;

    /* Open the SQLite database */
    rc = sqlite3_open("example.db", &db);
    
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    } else {
        fprintf(stderr, "Opened database successfully\n");
    }

    /* Create a table */
    create_table(db);

    /* Insert some data */
    insert_data(db, "Alice", 30);
    insert_data(db, "Bob", 25);
    insert_data(db, "Charlie", 35);

    /* Query the data */
    query_data(db);

    /* Close the database */
    sqlite3_close(db);
    return 0;
}

/* Function to create a new table in the SQLite database */
void create_table(sqlite3 *db) {
    char *sql = "CREATE TABLE IF NOT EXISTS PERSON("
                "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                "NAME TEXT NOT NULL,"
                "AGE INT NOT NULL);";

    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Table created successfully\n");
    }
}

/* Function to insert data into the PERSON table */
void insert_data(sqlite3 *db, const char *name, int age) {
    char sql[100];
    sprintf(sql, "INSERT INTO PERSON (NAME, AGE) VALUES ('%s', %d);", name, age);
    
    char *errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error during insertion: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Inserted data: %s, %d\n", name, age);
    }
}

/* Function to query and display data from the PERSON table */
void query_data(sqlite3 *db) {
    const char *sql = "SELECT * FROM PERSON;";
    char *errMsg = 0;

    fprintf(stdout, "Querying data from PERSON table:\n");
    int rc = sqlite3_exec(db, sql, callback, 0, &errMsg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error during querying: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

/* Callback function to process queried data */
static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}