//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_INVASIVE_LENGTH 20

// Invasive function prototypes
void invasive_replace(char *sentence, char *invasive_words[]);
void invasive_insert(char *sentence, char *invasive_words[]);
void invasive_delete(char *sentence, char *invasive_words[]);

int main() {
    // Initialize variables
    char sentence[MAX_SENTENCE_LENGTH];
    char invasive_words[MAX_INVASIVE_LENGTH][20];
    int i, j;

    // Read sentence from user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Initialize invasive words array
    for (i = 0; i < MAX_INVASIVE_LENGTH; i++) {
        invasive_words[i][0] = '\0';
    }

    // Prompt user for invasive words
    printf("Enter %d invasive words: ", MAX_INVASIVE_LENGTH);
    for (i = 0; i < MAX_INVASIVE_LENGTH; i++) {
        fgets(invasive_words[i], 20, stdin);
    }

    // Invasive replace
    invasive_replace(sentence, invasive_words);

    // Invasive insert
    invasive_insert(sentence, invasive_words);

    // Invasive delete
    invasive_delete(sentence, invasive_words);

    // Print final sentence
    printf("Final sentence: %s\n", sentence);

    return 0;
}

// Invasive functions
void invasive_replace(char *sentence, char *invasive_words[]) {
    int i, j;

    for (i = 0; i < strlen(sentence); i++) {
        for (j = 0; j < MAX_INVASIVE_LENGTH; j++) {
            if (strstr(sentence, invasive_words[j]) != NULL) {
                sentence[i] = invasive_words[j][0];
                break;
            }
        }
    }
}

void invasive_insert(char *sentence, char *invasive_words[]) {
    int i, j;

    for (i = 0; i < strlen(sentence); i++) {
        for (j = 0; j < MAX_INVASIVE_LENGTH; j++) {
            if (strstr(sentence, invasive_words[j]) != NULL) {
                sentence[i + j] = invasive_words[j][0];
                break;
            }
        }
    }
}

void invasive_delete(char *sentence, char *invasive_words[]) {
    int i, j;

    for (i = 0; i < strlen(sentence); i++) {
        for (j = 0; j < MAX_INVASIVE_LENGTH; j++) {
            if (strstr(sentence, invasive_words[j]) != NULL) {
                sentence[i] = '\0';
                break;
            }
        }
    }
}