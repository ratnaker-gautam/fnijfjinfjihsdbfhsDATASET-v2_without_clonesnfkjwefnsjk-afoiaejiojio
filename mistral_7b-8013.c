//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Struct to hold query results
typedef struct {
    int id;
    char name[50];
    float price;
} Product;

// Callback function to process query results
static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
    Product *pProduct = (Product *) malloc(sizeof(Product));

    if (argc == 3) {
        sscanf(argv[1], "%d", &(pProduct->id));
        strcpy(pProduct->name, argv[2]);
        sscanf(argv[3], "%f", &(pProduct->price));

        printf("| %-5d | %-20s | %-8.2f |\n", pProduct->id, pProduct->name, pProduct->price);
        free(pProduct);
    }

    return 0;
}

int main(int argc, char *argv[]) {
    sqlite3 *pDB;
    char *zErrMsg = 0;
    int rc;

    // Open database
    rc = sqlite3_open("products.db", &pDB);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(pDB));
        sqlite3_close(pDB);
        return 1;
    }

    // Create table if it doesn't exist
    char *sql_create_table = "CREATE TABLE IF NOT EXISTS products ("
                              "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                              "name TEXT NOT NULL,"
                              "price REAL NOT NULL);";

    rc = sqlite3_exec(pDB, sql_create_table, 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    // Insert sample data
    char *sql_insert = "INSERT INTO products (name, price) VALUES"
                        "('Apple', 0.5),"
                        "('Banana', 0.3),"
                        "('Orange', 0.7);";

    rc = sqlite3_exec(pDB, sql_insert, 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    // Query data and display it
    char *sql_query = "SELECT id, name, price FROM products;";

    rc = sqlite3_exec(pDB, sql_query, callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        printf("| ID | Name          | Price |\n");
        printf("------------------------------------\n");
    }

    // Close database
    sqlite3_close(pDB);

    return 0;
}