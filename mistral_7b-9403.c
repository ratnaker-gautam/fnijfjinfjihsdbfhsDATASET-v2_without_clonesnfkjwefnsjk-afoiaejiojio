//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORDS 50

typedef struct Word {
    char *word;
    int count;
    struct Word *next;
} Word;

int main(void) {
    Word *words = NULL;
    char line[MAX_LINE_LENGTH];
    char *token;

    puts("Hello there, welcome to the most joyful Memory Management Program ever!");

    while (fgets(line, sizeof(line), stdin) != NULL) {
        token = strtok(line, " ,.\n"); // Split line into words

        while (token != NULL) {
            int word_exists = 0;
            Word *current = words;

            while (current != NULL) {
                if (strcmp(current->word, token) == 0) {
                    current->count++;
                    word_exists = 1;
                    break;
                }
                current = current->next;
            }

            if (!word_exists) {
                Word *new_word = (Word *) malloc(sizeof(Word));

                if (new_word == NULL) {
                    puts("Oopsie daisy! Memory is full. Exiting program.");
                    exit(EXIT_FAILURE);
                }

                new_word->word = strdup(token);
                new_word->count = 1;
                new_word->next = words;
                words = new_word;
            }

            token = strtok(NULL, " ,.\n");
        }
    }

    puts("\nYippee! Let's count the words and free the memory:");

    Word *current = words;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        free(current->word);
        Word *temp = current;
        current = current->next;
        free(temp);
    }

    return EXIT_SUCCESS;
}