//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

typedef struct {
    int id;
    char name[50];
    float price;
} Product;

void callback(void *not_used, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
}

int main() {
    sqlite3 *db;
    int rc;
    char *zErrMsg = 0;
    int num_cols;

    rc = sqlite3_open("products.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    rc = sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS products (id INTEGER PRIMARY KEY, name TEXT, price REAL);", 0, 0, &zErrMsg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    Product products[5] = {
        {1, "Apple", 0.5},
        {2, "Banana", 0.3},
        {3, "Orange", 0.6},
        {4, "Mango", 0.7},
        {5, "Pineapple", 0.4}
    };

    for (int i = 0; i < 5; i++) {
        char sql[100];
        snprintf(sql, sizeof(sql), "INSERT INTO products(name, price) VALUES('%s', %f)", products[i].name, products[i].price);
        rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);

        if (rc != SQLITE_OK) {
            fprintf(stderr, "SQL error: %s\n", zErrMsg);
            sqlite3_free(zErrMsg);
        }
    }

    char sql_select[100];
    printf("Selecting all data from table products:\n");
    snprintf(sql_select, sizeof(sql_select), "SELECT * FROM products;");
    rc = sqlite3_exec(db, sql_select, callback, 0, &zErrMsg);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    sqlite3_close(db);

    return 0;
}