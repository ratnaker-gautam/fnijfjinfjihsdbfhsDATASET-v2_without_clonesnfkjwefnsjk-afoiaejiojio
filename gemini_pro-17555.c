//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <limits.h>

typedef struct node {
    char *word;
    struct node *next;
} node_t;

node_t *head = NULL;

int add_word(char *word) {
    node_t *new_node = malloc(sizeof(node_t));
    if (new_node == NULL) {
        return -1;
    }
    new_node->word = strdup(word);
    if (new_node->word == NULL) {
        free(new_node);
        return -1;
    }
    new_node->next = head;
    head = new_node;
    return 0;
}

int load_dictionary(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }
    char buf[BUFSIZ];
    while (fgets(buf, sizeof(buf), fp) != NULL) {
        char *word = strtok(buf, "\n");
        if (word != NULL) {
            if (add_word(word) != 0) {
                fclose(fp);
                return -1;
            }
        }
    }
    fclose(fp);
    return 0;
}

int check_spelling(char *word) {
    node_t *current = head;
    while (current != NULL) {
        if (strcmp(word, current->word) == 0) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (load_dictionary(argv[1]) != 0) {
        fprintf(stderr, "Error loading dictionary.\n");
        return EXIT_FAILURE;
    }

    char buf[BUFSIZ];
    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        char *word = strtok(buf, " \n");
        while (word != NULL) {
            if (check_spelling(word) == 0) {
                fprintf(stderr, "%s is misspelled.\n", word);
            }
            word = strtok(NULL, " \n");
        }
    }

    return EXIT_SUCCESS;
}