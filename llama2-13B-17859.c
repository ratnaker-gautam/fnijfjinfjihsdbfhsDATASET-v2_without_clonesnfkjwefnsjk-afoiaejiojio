//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 10000
#define MAX_STR_LEN 20

struct customer {
    char name[MAX_STR_LEN];
    char address[MAX_STR_LEN];
    int age;
};

struct transaction {
    int amount;
    char description[MAX_STR_LEN];
    struct customer *customer;
};

struct database {
    struct transaction transactions[DATABASE_SIZE];
};

void init_database(struct database *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->transactions[i].amount = (int) (rand() % 100) + 1;
        sprintf(db->transactions[i].description, "Customer %d spent %d on %s", i, db->transactions[i].amount, "random item");
        db->transactions[i].customer = NULL;
    }
}

void add_transaction(struct database *db, struct transaction *t) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (db->transactions[i].customer == NULL) {
            db->transactions[i] = *t;
            db->transactions[i].customer = t->customer;
            break;
        }
    }
}

void print_database(struct database *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        printf("%d: %d on %s\n", i, db->transactions[i].amount, db->transactions[i].description);
    }
}

int main() {
    struct database db;
    struct transaction t;

    init_database(&db);

    t.amount = 50;
    t.description[0] = 'C';
    t.customer = malloc(sizeof(struct customer));
    t.customer->name[0] = 'A';
    t.customer->address[0] = '123';
    t.customer->age = 25;

    add_transaction(&db, &t);

    print_database(&db);

    return 0;
}