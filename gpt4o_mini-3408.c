//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

void execute_query(sqlite3 *db, const char *query) {
    char *err_msg = 0;
    int rc = sqlite3_exec(db, query, 0, 0, &err_msg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Query executed successfully: %s\n", query);
    }
}

int display_data(void *NotUsed, int argc, char **argv, char **azColName) {
    NotUsed = 0; // Prevent unused variable warning

    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS Experiment ("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "Name TEXT NOT NULL,"
                      "Timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
                      "Result REAL NOT NULL);";
    execute_query(db, sql);
}

void insert_record(sqlite3 *db, const char *name, double result) {
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO Experiment (Name, Result) VALUES ('%s', %f);", name, result);
    execute_query(db, sql);
}

void query_records(sqlite3 *db) {
    const char *sql = "SELECT * FROM Experiment;";
    char *err_msg = 0;

    int rc = sqlite3_exec(db, sql, display_data, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to select data: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

int main() {
    sqlite3 *db;
    int rc = sqlite3_open("scientific_experiments.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    } else {
        printf("Opened database successfully.\n");
    }

    create_table(db);

    insert_record(db, "Experiment 1", 123.45);
    insert_record(db, "Experiment 2", 67.89);
    insert_record(db, "Experiment 3", 101.12);

    printf("Records in the Experiment table:\n");
    query_records(db);

    sqlite3_close(db);
    return 0;
}