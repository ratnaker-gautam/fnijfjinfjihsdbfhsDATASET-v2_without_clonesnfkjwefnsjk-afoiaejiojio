//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 1000
#define KEY_LENGTH 50

typedef struct HashNode {
    char key[KEY_LENGTH];
    int count;
} HashNode;

HashNode table[TABLE_SIZE];

int hash_func(char *key) {
    int hash = 0;
    for (int i = 0; i < strlen(key); i++) {
        hash += toupper(key[i]);
    }
    return hash % TABLE_SIZE;
}

void insert(char *key) {
    int index = hash_func(key);
    HashNode *node = &table[index];
    strcpy(node->key, key);
    node->count++;
}

int search(char *key) {
    int index = hash_func(key);
    HashNode *node = &table[index];
    if (strcmp(node->key, key) == 0) {
        return node->count;
    }
    return 0;
}

void detect_spam(char *message) {
    char *keywords[10] = {
        "viagra",
        "cialis",
        "levitra",
        "priapus",
        "erectile",
        "male enhancement",
        "free trial",
        "discount",
        "order now",
        "click here"
    };

    for (int i = 0; i < 10; i++) {
        int count = search(keywords[i]);
        if (count > 0) {
            printf("Spam detected: %s contains the keyword '%s' which appears %d times in the hash table.\n", message, keywords[i], count);
            break;
        }
    }
}

int main() {
    char message[1000];

    while (1) {
        printf("Enter a message: ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';

        detect_spam(message);
    }

    return 0;
}