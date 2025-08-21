//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 1000000

typedef struct {
    int key;
    int value;
} Entry;

Entry hash_table[SIZE];

unsigned int hash(int key) {
    unsigned int hash = 5381;
    int shift = 5;

    for (int i = 0; i < (int)sizeof(int) * 2; i++) {
        hash += (key >> (8 * (i & 3))) * 5381;
    }

    return hash % SIZE;
}

void insert(int key, int value) {
    int index = hash(key);

    for (int i = index; hash_table[i].key != -1; i = (i + 1) % SIZE) {
        if (hash_table[i].key == key) {
            hash_table[i].value = value;
            return;
        }
    }

    hash_table[index].key = key;
    hash_table[index].value = value;
}

int find(int key) {
    int index = hash(key);

    for (int i = index; hash_table[i].key != -1; i = (i + 1) % SIZE) {
        if (hash_table[i].key == key) {
            return hash_table[i].value;
        }
    }

    return -1;
}

int main() {
    clock_t start, end;
    double elapsed_time;

    for (int i = 0; i < SIZE; i++) {
        hash_table[i].key = -1;
    }

    start = clock();

    for (int i = 0; i < 10000; i++) {
        int key = rand() % SIZE;
        int value = rand() % 100;
        insert(key, value);
    }

    for (int i = 0; i < 10000; i++) {
        int key = rand() % SIZE;
        int value = find(key);
        if (value == -1) {
            printf("Error: Key %d not found.\n", key);
            break;
        }

        if (value != rand() % 100) {
            printf("Error: Value of key %d is incorrect.\n", key);
            break;
        }
    }

    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time elapsed: %.9f seconds\n", elapsed_time);

    return 0;
}