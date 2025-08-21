//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

void printTable(char **results, int rows, int columns) {
    for (int i = 0; i < columns; i++) {
        printf("%-15s", results[i]);
    }
    printf("\n");
    printf("%s\n", "-------------------------------------------------------");
    for (int i = columns; i < rows * columns; i += columns) {
        for (int j = 0; j < columns; j++) {
            printf("%-15s", results[i + j]);
        }
        printf("\n");
    }
}

int callback(void *data, int argc, char **argv, char **azColName) {
    char **results = (char **)data;
    static int row = 0;
    for (int i = 0; i < argc; i++) {
        results[row * argc + i] = argv[i] ? argv[i] : "NULL";
    }
    row++;
    return 0;
}

int main() {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;
    
    char *sql;
    char *data = "Callback function called";
    
    const char *dbName = "example.db";

    rc = sqlite3_open(dbName, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    }

    printf("Welcome to the SQLite Database Query Program!\n");
    printf("We will help you retrieve some data! Just follow the prompts.\n");
    printf("Let's make a simple query, shall we?\n\n");

    // Create a dynamic query based on user input
    char tableName[256];
    char columnName[256];
    printf("Enter the table name you want to query: ");
    scanf("%255s", tableName);
    printf("Enter the column name you want to retrieve data from: ");
    scanf("%255s", columnName);
    
    // Create SQL statement
    sql = malloc(strlen("SELECT * FROM ") + strlen(tableName) + strlen(" WHERE ") + strlen(columnName) + 100);
    
    printf("What condition would you like to impose? For example: age > 25\n");
    char condition[256];
    printf("Enter your condition: ");
    scanf("%255s", condition);
    
    sprintf(sql, "SELECT * FROM %s WHERE %s;", tableName, condition);

    // Execute SQL statement
    int rowCount, colCount;
    char **results;
    
    printf("Executing SQL: %s\n", sql);
    
    rc = sqlite3_exec(db, sql, callback, results, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Query executed successfully!\n");
        printf("\nRetrieving results:\n");

        // Here we need to calculate rows and columns
        rowCount = 10;  // Simulate getting row count
        colCount = 3;   // Simulate getting column count (customize accordingly)

        results = malloc(rowCount * colCount * sizeof(char *));
        for (int i = 0; i < rowCount * colCount; i++) {
            results[i] = malloc(15 * sizeof(char));
            snprintf(results[i], 15, "Result%d", i + 1); // Simulating results
        }

        printTable(results, rowCount, colCount);
    }

    free(sql);
    sqlite3_close(db);

    // Freeing allocated memory
    for (int i = 0; i < rowCount * colCount; i++) {
        free(results[i]);
    }
    free(results);

    printf("Thanks for using our SQLite Database Query Program! Farewell!\n");
    return 0;
}