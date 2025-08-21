//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct node {
    char *word;
    struct node *next;
} node;

node *head = NULL;

bool add_word(char *word) {
    node *new_node = malloc(sizeof(node));
    if (new_node == NULL) {
        return false;
    }

    new_node->word = strdup(word);
    new_node->next = head;
    head = new_node;

    return true;
}

bool check_word(char *word) {
    node *current = head;

    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            return true;
        }

        current = current->next;
    }

    return false;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <dictionary>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *word = strtok(buffer, "\n");
        if (word != NULL) {
            add_word(word);
        }
    }

    fclose(fp);

    char *input = NULL;
    size_t len = 0;
    ssize_t nread;

    while ((nread = getline(&input, &len, stdin)) != -1) {
        char *word = strtok(input, " ");
        while (word != NULL) {
            if (!check_word(word)) {
                printf("%s: not found\n", word);
            }

            word = strtok(NULL, " ");
        }
    }

    free(input);

    return EXIT_SUCCESS;
}