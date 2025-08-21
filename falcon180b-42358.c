//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_SIZE 100
#define MAX_INDEX_SIZE 10
#define INDEX_SIZE 5

typedef struct {
    int data[MAX_DATA_SIZE];
    int index[MAX_INDEX_SIZE][INDEX_SIZE];
} Database;

void initialize_database(Database *db) {
    for (int i = 0; i < MAX_DATA_SIZE; i++) {
        db->data[i] = rand() % 100;
    }
    for (int i = 0; i < MAX_INDEX_SIZE; i++) {
        for (int j = 0; j < INDEX_SIZE; j++) {
            db->index[i][j] = rand() % MAX_DATA_SIZE;
        }
    }
}

void print_database(Database *db) {
    printf("Data:\n");
    for (int i = 0; i < MAX_DATA_SIZE; i++) {
        printf("%d ", db->data[i]);
    }
    printf("\n");

    printf("Index:\n");
    for (int i = 0; i < MAX_INDEX_SIZE; i++) {
        for (int j = 0; j < INDEX_SIZE; j++) {
            printf("%d ", db->index[i][j]);
        }
        printf("\n");
    }
}

void sort_database(Database *db) {
    for (int i = 0; i < MAX_DATA_SIZE; i++) {
        for (int j = i + 1; j < MAX_DATA_SIZE; j++) {
            if (db->data[i] > db->data[j]) {
                int temp = db->data[i];
                db->data[i] = db->data[j];
                db->data[j] = temp;
            }
        }
    }
}

void search_database(Database *db, int key) {
    int index = rand() % MAX_INDEX_SIZE;
    int data_index = db->index[index][0];
    while (db->data[data_index]!= key) {
        data_index = db->index[index][data_index % INDEX_SIZE + 1];
    }
    printf("Found key %d at index %d\n", key, data_index);
}

int main() {
    Database db;
    initialize_database(&db);
    print_database(&db);
    sort_database(&db);
    printf("Sorted database:\n");
    print_database(&db);
    int key = rand() % 100;
    search_database(&db, key);
    return 0;
}