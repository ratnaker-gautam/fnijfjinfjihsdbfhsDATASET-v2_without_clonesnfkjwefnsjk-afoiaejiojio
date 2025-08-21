//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A word is a sequence of non-whitespace characters.
#define IS_WORD_CHAR(c) ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))

// A word is a sequence of non-whitespace characters.
#define IS_WHITESPACE(c) (c == ' ' || c == '\t' || c == '\n' || c == '\r')

// A word is a sequence of non-whitespace characters.
#define IS_DELIMITER(c) (c == ',' || c == '.' || c == ';' || c == ':')

// A word is a sequence of non-whitespace characters.
#define IS_PUNCTUATION(c) (c == '\'' || c == '"' || c == '(' || c == ')' || c == '[' || c == ']')

// A word is a sequence of non-whitespace characters.
#define IS_NUMBER(c) (c >= '0' && c <= '9')

// A word is a sequence of non-whitespace characters.
#define IS_SYMBOL(c) (c == '!' || c == '?' || c == '&' || c == '*' || c == '^' || c == '%')

// A word is a sequence of non-whitespace characters.
#define IS_CONTROL_CHAR(c) (c == '\0' || c == '\a' || c == '\b' || c == '\f' || c == '\v' || c == '\e')

typedef struct word_node {
    char *word;
    int count;
    struct word_node *next;
} word_node_t;

typedef struct word_list {
    word_node_t *head;
    word_node_t *tail;
} word_list_t;

void word_list_init(word_list_t *list) {
    list->head = NULL;
    list->tail = NULL;
}

void word_list_add(word_list_t *list, char *word) {
    word_node_t *node = malloc(sizeof(word_node_t));
    node->word = strdup(word);
    node->count = 1;
    node->next = NULL;

    if (list->head == NULL) {
        list->head = node;
        list->tail = node;
    } else {
        list->tail->next = node;
        list->tail = node;
    }
}

void word_list_increment(word_list_t *list, char *word) {
    word_node_t *node = list->head;

    while (node != NULL) {
        if (strcmp(node->word, word) == 0) {
            node->count++;
            return;
        }

        node = node->next;
    }

    word_list_add(list, word);
}

void word_list_print(word_list_t *list) {
    word_node_t *node = list->head;

    while (node != NULL) {
        printf("%s: %d\n", node->word, node->count);
        node = node->next;
    }
}

void word_list_free(word_list_t *list) {
    word_node_t *node = list->head;

    while (node != NULL) {
        word_node_t *next = node->next;
        free(node->word);
        free(node);
        node = next;
    }

    list->head = NULL;
    list->tail = NULL;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <text file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    word_list_t word_list;
    word_list_init(&word_list);

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *word_start = buffer;
        char *word_end = buffer;

        while (*word_end != '\0') {
            if (IS_WHITESPACE(*word_end) || IS_DELIMITER(*word_end) || IS_PUNCTUATION(*word_end) || IS_NUMBER(*word_end) || IS_SYMBOL(*word_end) || IS_CONTROL_CHAR(*word_end)) {
                if (word_start != word_end) {
                    *word_end = '\0';
                    word_list_increment(&word_list, word_start);
                }

                word_start = word_end + 1;
            }

            word_end++;
        }

        if (word_start != word_end) {
            *word_end = '\0';
            word_list_increment(&word_list, word_start);
        }
    }

    fclose(fp);

    word_list_print(&word_list);
    word_list_free(&word_list);

    return EXIT_SUCCESS;
}