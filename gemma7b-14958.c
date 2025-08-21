//Gemma-7B DATASET v1.0 Category: Word Count Tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

void insert(Node** head, char data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

int countWords(Node* head) {
    int words = 0;
    char* currentWord = NULL;

    while (head) {
        if (currentWord == NULL || head->data != ' ') {
            currentWord = malloc(20);
            currentWord[0] = '\0';
            words++;
        }

        strcat(currentWord, &head->data);

        if (head->next == NULL) {
            free(currentWord);
        }

        head = head->next;
    }

    return words;
}

int main() {
    Node* head = NULL;
    insert(&head, 'a');
    insert(&head, 'b');
    insert(&head, 'c');
    insert(&head, ' ');
    insert(&head, 'd');
    insert(&head, 'e');
    insert(&head, ' ');
    insert(&head, 'f');
    insert(&head, 'g');

    int wordCount = countWords(head);

    printf("Word count: %d\n", wordCount);

    return 0;
}