//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

node_t *head = NULL;

void add_word(char *word) {
    node_t *curr = head;
    node_t *prev = NULL;

    while (curr != NULL && strcmp(curr->word, word) != 0) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        curr = malloc(sizeof(node_t));
        curr->word = strdup(word);
        curr->count = 1;
        curr->next = NULL;

        if (prev == NULL) {
            head = curr;
        } else {
            prev->next = curr;
        }
    } else {
        curr->count++;
    }
}

void print_words() {
    node_t *curr = head;

    while (curr != NULL) {
        printf("%s: %d\n", curr->word, curr->count);
        curr = curr->next;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <filename>\n", argv[0]);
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
        char *word = strtok(line, " \n\t");
        while (word != NULL) {
            add_word(word);
            word = strtok(NULL, " \n\t");
        }
    }

    free(line);
    fclose(fp);

    print_words();

    return EXIT_SUCCESS;
}