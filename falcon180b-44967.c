//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int spam;
} Word;

int main() {
    FILE *file;
    char line[1024];
    int num_words = 0;
    Word words[MAX_WORDS];

    // Initialize all words to non-spam
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].spam = 0;
    }

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read in the input file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Split the line into words
        char *token = strtok(line, " \t\r\n\f");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            // Convert the word to lowercase
            Word *w = &words[num_words++];
            w->word = strdup(token);
            for (int i = 0; i < strlen(w->word); i++) {
                w->word[i] = tolower(w->word[i]);
            }
            // Check if the word is a spam word
            if (strcmp(w->word, "spam") == 0) {
                w->spam = 1;
            }
            token = strtok(NULL, " \t\r\n\f");
        }
    }

    // Close the input file
    fclose(file);

    // Check for spam
    for (int i = 0; i < num_words; i++) {
        if (words[i].spam) {
            printf("Spam detected.\n");
            exit(1);
        }
    }

    // No spam detected
    printf("No spam detected.\n");

    return 0;
}