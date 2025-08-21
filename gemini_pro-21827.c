//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

node_t *head = NULL;

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    while ((nread = getline(&line, &len, fp)) != -1) {
        char *word = strtok(line, " ");
        while (word != NULL) {
            node_t *node = head;
            while (node != NULL) {
                if (strcmp(node->word, word) == 0) {
                    node->count++;
                    break;
                }
                node = node->next;
            }
            if (node == NULL) {
                node = malloc(sizeof(node_t));
                node->word = strdup(word);
                node->count = 1;
                node->next = head;
                head = node;
            }
            word = strtok(NULL, " ");
        }
    }

    node_t *node = head;
    while (node != NULL) {
        printf("%s: %d\n", node->word, node->count);
        node = node->next;
    }

    fclose(fp);
    return EXIT_SUCCESS;
}