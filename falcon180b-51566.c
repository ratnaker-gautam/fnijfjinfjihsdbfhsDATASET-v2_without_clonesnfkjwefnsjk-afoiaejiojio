//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEXES 10
#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 200

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Index;

Index indexes[MAX_INDEXES];
int num_indexes = 0;

void add_index(char* key, char* value) {
    if (num_indexes >= MAX_INDEXES) {
        printf("Error: Maximum number of indexes reached.\n");
        return;
    }
    strcpy(indexes[num_indexes].key, key);
    strcpy(indexes[num_indexes].value, value);
    num_indexes++;
}

void search_index(char* key) {
    int i;
    for (i = 0; i < num_indexes; i++) {
        if (strcmp(indexes[i].key, key) == 0) {
            printf("%s: %s\n", key, indexes[i].value);
            return;
        }
    }
    printf("Index not found.\n");
}

void delete_index(char* key) {
    int i;
    for (i = 0; i < num_indexes; i++) {
        if (strcmp(indexes[i].key, key) == 0) {
            memmove(&indexes[i], &indexes[i+1], (num_indexes - i - 1) * sizeof(Index));
            num_indexes--;
            return;
        }
    }
    printf("Index not found.\n");
}

int main() {
    add_index("John", "25");
    add_index("Jane", "30");
    add_index("Bob", "20");
    search_index("John");
    delete_index("Jane");
    search_index("Jane");
    return 0;
}