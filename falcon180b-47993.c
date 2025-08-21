//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_SEARCH 100

typedef struct {
    char *key;
    int value;
} record_t;

int search(record_t *table, int size, char *key) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(table[i].key, key) == 0) {
            return table[i].value;
        }
    }
    return -1;
}

int main() {
    int i;
    record_t table[MAX_SIZE];
    for (i = 0; i < MAX_SIZE; i++) {
        table[i].key = NULL;
        table[i].value = -1;
    }

    int size = 0;
    int max_size = MAX_SEARCH;
    char key[MAX_SEARCH];

    while (1) {
        printf("Enter a record (key value): ");
        scanf("%s", key);
        if (search(table, size, key) == -1) {
            if (size >= max_size) {
                printf("Table is full!\n");
            } else {
                strcpy(table[size].key, key);
                table[size].value = size;
                size++;
            }
        } else {
            printf("Record already exists!\n");
        }
    }

    return 0;
}