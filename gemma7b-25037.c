//Gemma-7B DATASET v1.0 Category: Cryptographic hash function ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define HASH_SIZE 256

typedef struct Node {
    uint32_t data;
    struct Node* next;
} Node;

void hash_insert(Node** head, uint32_t data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

uint32_t hash_search(Node* head, uint32_t data) {
    while (head) {
        if (head->data == data) {
            return 1;
        }
        head = head->next;
    }
    return 0;
}

uint32_t hash_function(char* str) {
    uint32_t hash = 0;
    int i = 0;

    while (str[i] != '\0') {
        hash = (hash << 5) ^ str[i] + hash;
        i++;
    }

    return hash;
}

int main() {
    char str[] = "Hello, world!";
    uint32_t hash = hash_function(str);

    printf("Hash of '%s': %u\n", str, hash);

    if (hash_search(NULL, hash) == 1) {
        printf("Data found!\n");
    } else {
        printf("Data not found.\n");
    }

    return 0;
}