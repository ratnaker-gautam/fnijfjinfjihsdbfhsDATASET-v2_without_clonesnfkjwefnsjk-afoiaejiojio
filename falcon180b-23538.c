//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000

typedef struct {
    int key;
    int value;
} pair;

pair* create_table(int size) {
    pair* table = (pair*) malloc(sizeof(pair) * size);
    if (!table) {
        printf("Error: Unable to allocate memory for table.\n");
        exit(1);
    }
    memset(table, 0, sizeof(pair) * size);
    return table;
}

void insert_pair(pair* table, int key, int value) {
    int index = key % MAX_SIZE;
    table[index].key = key;
    table[index].value = value;
}

int search_pair(pair* table, int key) {
    int index = key % MAX_SIZE;
    if (table[index].key == key) {
        return table[index].value;
    }
    return -1;
}

int main() {
    pair* table = create_table(MAX_SIZE);

    int n, key, value;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%d %d", &key, &value);
        insert_pair(table, key, value);
    }

    int m, search_key;
    scanf("%d", &m);

    for (int i = 0; i < m; i++) {
        scanf("%d", &search_key);
        int result = search_pair(table, search_key);
        if (result!= -1) {
            printf("%d\n", result);
        } else {
            printf("Not found\n");
        }
    }

    return 0;
}