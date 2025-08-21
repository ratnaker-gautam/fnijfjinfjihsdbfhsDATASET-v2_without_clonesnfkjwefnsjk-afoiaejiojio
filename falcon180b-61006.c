//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} Pair;

int main() {
    Pair table[MAX_SIZE];
    int count = 0;
    char input[MAX_SIZE];
    char search[MAX_SIZE];

    // Initialize the hash table
    for (int i = 0; i < MAX_SIZE; i++) {
        table[i].key = NULL;
        table[i].value = -1;
    }

    // Read input from user
    printf("Enter key-value pairs (enter 'done' when finished):\n");

    while (fgets(input, MAX_SIZE, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        // Split input into key and value
        char *token = strtok(input, " ");
        table[count].key = strdup(token);
        token = strtok(NULL, " ");
        table[count].value = atoi(token);
        count++;
    }

    // Search for a key in the hash table
    printf("Enter a key to search for:\n");
    fgets(search, MAX_SIZE, stdin);
    int index = hash(search) % MAX_SIZE;

    while (table[index].key!= NULL) {
        if (strcmp(search, table[index].key) == 0) {
            printf("Value: %d\n", table[index].value);
            return 0;
        }
        index = (index + 1) % MAX_SIZE;
    }

    printf("Key not found.\n");
    return 0;
}

// Hash function
int hash(char *key) {
    int sum = 0;
    while (*key) {
        sum += *key;
        key++;
    }
    return sum;
}