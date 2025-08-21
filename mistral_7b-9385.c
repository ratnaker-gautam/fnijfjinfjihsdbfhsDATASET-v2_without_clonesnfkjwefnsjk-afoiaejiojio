//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_LEN 256
#define BLOCK_SIZE 4096

typedef struct Node {
    char data[MAX_LEN];
    struct Node *next;
} Node;

void readFile(char *filename, Node **head) {
    int fd = open(filename, O_RDONLY);
    char buffer[BLOCK_SIZE];
    Node *current = NULL, *newNode = NULL;

    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (read(fd, buffer, BLOCK_SIZE) > 0) {
        if (!*head) {
            *head = malloc(sizeof(Node));
            strncpy((*head)->data, buffer, MAX_LEN);
            (*head)->next = NULL;
            current = *head;
        } else {
            while (current->next) {
                current = current->next;
            }

            newNode = malloc(sizeof(Node));
            strncpy(newNode->data, buffer, MAX_LEN);
            newNode->next = NULL;
            current->next = newNode;
            current = newNode;
        }
    }

    close(fd);
}

void writeFile(char *filename, Node *head) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    Node *current = head;

    if (fd < 0) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }

    while (current) {
        write(fd, current->data, strlen(current->data));
        current = current->next;
    }

    close(fd);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Node *head = NULL;
    readFile(argv[1], &head);
    writeFile(argv[2], head);

    Node *current = head;
    while (current) {
        printf("%s\n", current->data);
        current = current->next;
    }

    Node *temp;
    while (head) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return EXIT_SUCCESS;
}