//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *key;
    int value;
} Entry;

void insert(Entry *table, char *key, int value) {
    int i = 0;
    while (i < MAX_SIZE && table[i].key!= NULL) {
        if (strcmp(table[i].key, key) == 0) {
            table[i].value = value;
            return;
        }
        i++;
    }
    if (i == MAX_SIZE) {
        printf("Table is full\n");
        return;
    }
    table[i].key = strdup(key);
    table[i].value = value;
}

int search(Entry *table, char *key) {
    int i = 0;
    while (i < MAX_SIZE && table[i].key!= NULL) {
        if (strcmp(table[i].key, key) == 0) {
            return table[i].value;
        }
        i++;
    }
    return -1;
}

void delete(Entry *table, char *key) {
    int i = 0;
    while (i < MAX_SIZE && table[i].key!= NULL) {
        if (strcmp(table[i].key, key) == 0) {
            free(table[i].key);
            table[i].key = NULL;
            table[i].value = -1;
            return;
        }
        i++;
    }
}

int main() {
    Entry table[MAX_SIZE];
    int choice, value;
    char key[20];

    for (int i = 0; i < MAX_SIZE; i++) {
        table[i].key = NULL;
        table[i].value = -1;
    }

    while (1) {
        printf("\n1. Insert\n2. Search\n3. Delete\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter key: ");
            scanf("%s", key);
            printf("Enter value: ");
            scanf("%d", &value);
            insert(table, key, value);
            break;

        case 2:
            printf("Enter key: ");
            scanf("%s", key);
            value = search(table, key);
            if (value == -1) {
                printf("Key not found\n");
            } else {
                printf("Value: %d\n", value);
            }
            break;

        case 3:
            printf("Enter key: ");
            scanf("%s", key);
            delete(table, key);
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}