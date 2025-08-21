//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node;

node *createNode(char *word) {
    node *new_node = malloc(sizeof(node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void insertNodeIntoList(node **head, node *new_node) {
    if (*head == NULL) {
        *head = new_node;
    } else if (strcmp(new_node->word, (*head)->word) < 0) {
        new_node->next = *head;
        *head = new_node;
    } else {
        insertNodeIntoList(&(*head)->next, new_node);
    }
}

void countWordsInFile(char *filename, node **head) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *word = strtok(buffer, " ");
        while (word != NULL) {
            node *new_node = createNode(word);
            insertNodeIntoList(head, new_node);
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);
}

void printWordCountList(node *head) {
    while (head != NULL) {
        printf("%s: %d\n", head->word, head->count);
        head = head->next;
    }
}

void freeWordCountList(node *head) {
    while (head != NULL) {
        node *next = head->next;
        free(head->word);
        free(head);
        head = next;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    node *head = NULL;
    countWordsInFile(argv[1], &head);
    printWordCountList(head);
    freeWordCountList(head);
    return 0;
}