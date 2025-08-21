//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

typedef struct {
    int id;
    char name[50];
    float price;
} Product;

void print_product(Product p) {
    printf("ID: %d, Name: %s, Price: %.2f\n", p.id, p.name, p.price);
}

static int callback(void *data, int argc, char **argv, char **azColName) {
    Product *product = (Product *)data;
    if (argc == 3) {
        strcpy(product->name, argv[1]);
        product->price = atof(argv[2]);
    } else if (argc == 0) {
        print_product(*(Product *)data);
    }
    return 0;
}

int main() {
    sqlite3 *db;
    int rc;
    char *zErrMsg = 0;
    int num_products;
    Product products[10];

    rc = sqlite3_open("products.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    rc = sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS products (id INTEGER PRIMARY KEY, name TEXT, price REAL)", 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    rc = sqlite3_exec(db, "INSERT INTO products (name, price) VALUES ('Apple', 0.99)", 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    rc = sqlite3_exec(db, "INSERT INTO products (name, price) VALUES ('Banana', 0.49)", 0, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    rc = sqlite3_exec(db, "SELECT name, price FROM products", products, sizeof(products)/sizeof(Product), callback);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    num_products = rc;
    printf("Number of products: %d\n", num_products);

    sqlite3_close(db);

    return 0;
}