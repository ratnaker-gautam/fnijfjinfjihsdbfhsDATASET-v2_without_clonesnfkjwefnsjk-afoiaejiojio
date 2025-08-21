//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS_IN_LINE 128
#define SEPARATOR " ,.!?\n"

typedef struct Word {
    char *value;
    size_t length;
    struct Word *next;
} Word;

Word *create_word(char *str) {
    Word *new_word = (Word *)malloc(sizeof(Word));

    if (new_word == NULL) {
        printf("Out of memory!\n");
        exit(EXIT_FAILURE);
    }

    size_t length = strlen(str) + 1;
    new_word->value = (char *)malloc(length);
    if (new_word->value == NULL) {
        free(new_word);
        printf("Out of memory!\n");
        exit(EXIT_FAILURE);
    }

    strcpy(new_word->value, str);
    new_word->length = length;
    new_word->next = NULL;

    return new_word;
}

void add_word_to_list(Word **head, Word *new_word) {
    if (*head == NULL) {
        *head = new_word;
        return;
    }

    Word *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_word;
}

void process_line(Word **line, char *input_line) {
    char *token = strtok(input_line, SEPARATOR);
    while (token != NULL) {
        Word *new_word = create_word(token);
        add_word_to_list(line, new_word);
        token = strtok(NULL, SEPARATOR);
    }
}

void print_list(Word *head) {
    Word *current = head;
    while (current != NULL) {
        printf("%.*s", (int)current->length, current->value);
        if (current->next != NULL) {
            printf(" ");
        }
        current = current->next;
    }
    printf("\n");
}

int main() {
    Word *current_line = NULL;
    char input_line[MAX_LINE_LENGTH];

    printf("Text Processor 3000!\n");
    printf("Enter lines of text, terminated by empty line.\n");

    while (fgets(input_line, MAX_LINE_LENGTH, stdin) != NULL) {
        if (strlen(input_line) > 0 && input_line[strlen(input_line) - 1] == '\n') {
            input_line[strlen(input_line) - 1] = '\0';
        }

        process_line(&current_line, input_line);
    }

    print_list(current_line);

    Word *current = current_line;
    while (current != NULL) {
        Word *next = current->next;
        free(current->value);
        free(current);
        current = next;
    }

    return EXIT_SUCCESS;
}