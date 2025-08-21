//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS_PER_LINE 10
#define MAX_LINE_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000
#define DICTIONARY_FILE "dictionary.txt"

typedef struct Word {
    char *word;
    struct Word *next;
} Word;

Word *dictionary = NULL;
int num_words_checked = 0;
int num_errors = 0;

void add_word_to_dictionary(char *word) {
    Word *new_word = (Word *)malloc(sizeof(Word));
    new_word->word = strdup(word);
    new_word->next = dictionary;
    dictionary = new_word;
}

bool load_dictionary() {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return false;
    }

    char line[MAX_LINE_LENGTH];
    char *token = NULL;
    while (fgets(line, sizeof(line), file) != NULL) {
        token = strtok(line, " \t\n");
        while (token != NULL) {
            add_word_to_dictionary(token);
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
    return true;
}

void check_word(char *word) {
    Word *current = dictionary;
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            return;
        }
        current = current->next;
    }

    num_errors++;
    printf("Error: %s is not a valid word.\n", word);
}

void process_line(char *line) {
    char *token = strtok(line, " \t\n");
    int num_words_on_line = 0;
    while (token != NULL) {
        num_words_checked++;
        check_word(token);
        token = strtok(NULL, " \t\n");
        num_words_on_line++;
        if (num_words_on_line >= MAX_WORDS_PER_LINE) {
            printf("\n");
            break;
        }
    }
}

int main() {
    if (!load_dictionary()) {
        return 1;
    }

    char filename[100];
    printf("Enter file name: ");
    scanf("%s", filename);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        process_line(line);
    }

    fclose(file);

    printf("\nTotal words checked: %d\n", num_words_checked);
    printf("Errors found: %d\n", num_errors);

    return 0;
}