//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: careful
#include <stdio.h>

#define MAX_ELEMENTS 100

struct Database {
    int arr[MAX_ELEMENTS];
    int ind[MAX_ELEMENTS];
};

void add_to_db(struct Database *db, int element) {
    int i;

    if (db->ind[db->ind[db->ind[db->ind[db->ind[0]]]]] == 0) {
        db->ind[db->ind[db->ind[db->ind[db->ind[0]]]]] = 1;
        db->arr[db->arr[db->arr[db->arr[db->arr[0]]]]] = element;
    } else {
        printf("Element already exists in the database!\n");
    }
}

void delete_from_db(struct Database *db, int element) {
    int i;

    if (db->ind[db->ind[db->ind[db->ind[db->ind[0]]]]]!= 0) {
        printf("Element does not exist in the database!\n");
    } else if (db->arr[db->arr[db->arr[db->arr[db->arr[0]]]]] == element) {
        db->ind[db->ind[db->ind[db->ind[db->ind[0]]]]] = 0;
        db->arr[db->arr[db->arr[db->arr[db->arr[0]]]]] = -1;
    } else {
        int j;

        for (i = 1; i < db->ind[db->ind[db->ind[db->ind[db->ind[0]]]]]; i++) {
            for (j = 1; j < db->ind[db->ind[db->ind[db->ind[db->ind[i]]]]]; j++) {
                if (db->arr[db->arr[db->arr[db->arr[db->arr[j]]]]] == element) {
                    db->arr[db->arr[db->arr[db->arr[db->arr[j]]]]] = db->arr[db->arr[db->arr[db->arr[db->arr[i]]]]];
                    db->ind[db->ind[db->ind[db->ind[db->ind[j]]]]] = db->ind[db->ind[db->ind[db->ind[db->ind[i]]]]];
                }
            }
        }
    }
}

int search_db(struct Database *db, int element) {
    int i;

    if (db->ind[db->ind[db->ind[db->ind[db->ind[0]]]]] == 0) {
        printf("Element not found in the database!\n");
    } else if (db->arr[db->arr[db->arr[db->arr[db->arr[0]]]]] == element) {
        printf("Element found at position 0!\n");
    } else {
        int j;

        for (i = 1; i < db->ind[db->ind[db->ind[db->ind[db->ind[0]]]]]; i++) {
            for (j = 1; j < db->ind[db->ind[db->ind[db->ind[db->ind[i]]]]]; j++) {
                if (db->arr[db->arr[db->arr[db->arr[db->arr[j]]]]] == element) {
                    printf("Element found at position %d!\n", j);
                }
            }
        }
    }
}

void print_db(struct Database *db) {
    int i;

    printf("Database:\n");

    for (i = 1; i < db->ind[db->ind[db->ind[db->ind[db->ind[0]]]]]; i++) {
        printf("%d ", db->arr[db->arr[db->arr[db->arr[db->arr[i]]]]]);
    }

    printf("\n");
}

int main() {
    struct Database db;
    int i, element;

    for (i = 0; i < MAX_ELEMENTS; i++) {
        db.arr[i] = -1;
        db.ind[i] = 0;
    }

    add_to_db(&db, 1);
    add_to_db(&db, 2);
    add_to_db(&db, 3);
    add_to_db(&db, 4);
    add_to_db(&db, 5);

    search_db(&db, 1);
    search_db(&db, 6);
    search_db(&db, 2);
    search_db(&db, 3);
    search_db(&db, 4);
    search_db(&db, 5);
    search_db(&db, 6);

    delete_from_db(&db, 1);
    delete_from_db(&db, 3);
    delete_from_db(&db, 2);
    delete_from_db(&db, 4);
    delete_from_db(&db, 5);

    print_db(&db);

    return 0;
}