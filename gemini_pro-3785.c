//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _node {
    char *word;
    int count;
    struct _node *next;
} node;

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
    ssize_t read;

    node *head = NULL, *tail = NULL;

    while ((read = getline(&line, &len, fp)) != -1) {
        char *word = strtok(line, " \n\t");
        while (word != NULL) {
            node *n = malloc(sizeof(node));
            if (n == NULL) {
                perror("malloc");
                return EXIT_FAILURE;
            }

            n->word = strdup(word);
            if (n->word == NULL) {
                perror("strdup");
                free(n);
                return EXIT_FAILURE;
            }

            n->count = 1;
            n->next = NULL;

            if (head == NULL) {
                head = tail = n;
            } else {
                tail->next = n;
                tail = n;
            }

            word = strtok(NULL, " \n\t");
        }
    }

    free(line);
    fclose(fp);

    node *n = head;
    while (n != NULL) {
        printf("%s: %d\n", n->word, n->count);
        n = n->next;
    }

    return EXIT_SUCCESS;
}