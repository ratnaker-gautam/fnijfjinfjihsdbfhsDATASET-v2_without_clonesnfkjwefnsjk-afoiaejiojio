//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 50
#define MAX_VALUE_SIZE 100
#define MAX_NUM_KEYS 100
#define MAX_NUM_VALUES 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValue;

int numKeys = 0;
KeyValue keys[MAX_NUM_KEYS];

int main() {
    char input[MAX_VALUE_SIZE];
    char key[MAX_KEY_SIZE];
    int keyIndex;

    printf("Welcome to the C Database Indexing System!\n");

    while (1) {
        printf("\nEnter a command:\n");
        printf("1. Add key-value pair\n");
        printf("2. Search for value by key\n");
        printf("3. Exit\n");

        fgets(input, MAX_VALUE_SIZE, stdin);
        if (strcmp(input, "1") == 0) {
            printf("Enter key: ");
            fgets(key, MAX_KEY_SIZE, stdin);

            keyIndex = findKey(key);
            if (keyIndex == -1) {
                printf("Key not found.\n");
            } else {
                printf("Enter value: ");
                fgets(input, MAX_VALUE_SIZE, stdin);
                strcpy(keys[keyIndex].value, input);
            }
        } else if (strcmp(input, "2") == 0) {
            printf("Enter key: ");
            fgets(key, MAX_KEY_SIZE, stdin);

            keyIndex = findKey(key);
            if (keyIndex == -1) {
                printf("Key not found.\n");
            } else {
                printf("Value: %s\n", keys[keyIndex].value);
            }
        } else if (strcmp(input, "3") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}

int findKey(char key[]) {
    int i;

    for (i = 0; i < numKeys; i++) {
        if (strcmp(key, keys[i].key) == 0) {
            return i;
        }
    }

    return -1;
}