//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INPUT_FILE "input.txt"
#define OUTPUT_FILE "output.txt"

typedef struct Word {
    char* word;
    struct Word* next;
} Word;

Word* create_word(char* word) {
    Word* new_word = (Word*) malloc(sizeof(Word));
    new_word->word = strdup(word);
    new_word->next = NULL;
    return new_word;
}

void add_word(Word** head, Word* new_word) {
    if (*head == NULL) {
        *head = new_word;
    } else {
        Word* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_word;
    }
}

void read_file(Word** words, char* filename) {
    FILE* file = fopen(filename, "r");
    char buffer[256];
    char* token;

    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        token = strtok(buffer, " ");
        while (token != NULL) {
            add_word(words, create_word(token));
            token = strtok(NULL, " ");
        }
    }

    fclose(file);
}

void process_words(Word** words) {
    Word* current = *words;
    Word* previous = NULL;

    while (current != NULL) {
        if (strcmp(current->word, "apple") == 0) {
            if (previous != NULL) {
                previous->next = current->next;
            } else {
                *words = current->next;
            }
            free(current->word);
            free(current);
            current = previous;
        } else {
            previous = current;
            current = current->next;
        }
    }
}

void write_file(Word** words, char* filename) {
    FILE* file = fopen(filename, "w");
    Word* current = *words;

    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }

    while (current != NULL) {
        fprintf(file, "%s ", current->word);
        current = current->next;
    }

    fclose(file);
}

int main() {
    Word* words = NULL;

    read_file(&words, INPUT_FILE);
    process_words(&words);
    write_file(&words, OUTPUT_FILE);

    Word* current = words;
    while (current != NULL) {
        Word* next = current->next;
        free(current->word);
        free(current);
        current = next;
    }

    return 0;
}