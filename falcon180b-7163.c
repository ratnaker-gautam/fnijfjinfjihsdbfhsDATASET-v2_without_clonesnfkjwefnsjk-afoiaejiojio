//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} KeyValue;

int main() {
    int i, n;
    char input[MAX_SIZE];
    KeyValue *table[MAX_SIZE];
    char delimiter = ',';

    for (i = 0; i < MAX_SIZE; i++) {
        table[i] = NULL;
    }

    printf("Enter the number of key-value pairs: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter the %dth key-value pair (key,value): ", i+1);
        scanf("%s", input);

        char *key = strtok(input, &delimiter);
        int value = atoi(strtok(NULL, &delimiter));

        table[i] = (KeyValue*) malloc(sizeof(KeyValue));
        table[i]->key = strdup(key);
        table[i]->value = value;
    }

    char searchKey[MAX_SIZE];
    printf("Enter the key to search for: ");
    scanf("%s", searchKey);

    int index = hash(searchKey);
    KeyValue *result = table[index];

    if (result == NULL) {
        printf("Key not found.\n");
    } else {
        printf("Key found with value %d.\n", result->value);
    }

    return 0;
}

int hash(char *key) {
    int hashValue = 0;
    int i = 0;

    while (key[i]!= '\0') {
        hashValue += key[i];
        i++;
    }

    return hashValue % MAX_SIZE;
}