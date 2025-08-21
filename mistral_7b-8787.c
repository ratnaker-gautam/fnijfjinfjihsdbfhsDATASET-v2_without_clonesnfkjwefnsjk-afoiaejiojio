//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Node {
    char **data;
    struct Node *next;
} Node;

Node *readCSV(FILE *file);
void displayList(Node *head);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Node *head = readCSV(file);
    fclose(file);

    displayList(head);

    freeList(head);
    return 0;
}

Node *readCSV(FILE *file) {
    Node *head = NULL, *current = NULL, *nextNode = NULL;
    char line[1024];
    char *token = NULL;

    while (fgets(line, sizeof(line), file) != NULL) {
        current = (Node *)malloc(sizeof(Node));
        current->next = NULL;

        token = strtok(line, ",");
        current->data = (char **)malloc((strlen(token) + 1) * sizeof(char));
        strcpy(current->data[0], token);

        head = (Node *)realloc(head, sizeof(Node) + sizeof(Node *));
        head->next = current;

        while ((token = strtok(NULL, ",")) != NULL) {
            nextNode = (Node *)malloc(sizeof(Node));
            nextNode->data = (char *)malloc((strlen(token) + 1) * sizeof(char));
            strcpy(nextNode->data[0], token);

            current->next = nextNode;
            current = nextNode;
        }
    }

    return head;
}

void displayList(Node *head) {
    Node *current = head;

    while (current != NULL) {
        int i = 0;
        while (current->data[i] != NULL) {
            printf("%s%s", current->data[i], (i == (sizeof(current->data) / sizeof(current->data[0])) - 1) ? "\n" : ",");
            i++;
        }
        current = current->next;
    }
}

void freeList(Node *head) {
    Node *current = head;
    Node *nextNode = NULL;

    while (current != NULL) {
        nextNode = current->next;
        free(current->data);
        free(current);
        current = nextNode;
    }
}