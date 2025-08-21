//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *key;
    int value;
} Entry;

Entry table[MAX_SIZE];

int hash(char *key) {
    int sum = 0;
    int i;
    for (i = 0; key[i]!= '\0'; i++) {
        sum += key[i];
    }
    return sum % MAX_SIZE;
}

void insert(char *key, int value) {
    int index = hash(key);
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (table[i].key == NULL) {
            table[i].key = strdup(key);
            table[i].value = value;
            return;
        }
        if (strcmp(key, table[i].key) == 0) {
            table[i].value = value;
            return;
        }
    }
}

int search(char *key) {
    int index = hash(key);
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (table[i].key == NULL)
            continue;
        if (strcmp(key, table[i].key) == 0) {
            return table[i].value;
        }
    }
    return -1;
}

int main() {
    int i;
    char key[20];
    int value;

    for (i = 0; i < MAX_SIZE; i++) {
        table[i].key = NULL;
        table[i].value = -1;
    }

    printf("Enter the number of entries you want to insert:\n");
    scanf("%d", &i);

    printf("Enter the entries:\n");
    for (int j = 0; j < i; j++) {
        scanf("%s %d", key, &value);
        insert(key, value);
    }

    printf("Enter the key you want to search:\n");
    scanf("%s", key);

    int result = search(key);

    if (result == -1)
        printf("Key not found!\n");
    else
        printf("The value of the key is %d\n", result);

    return 0;
}