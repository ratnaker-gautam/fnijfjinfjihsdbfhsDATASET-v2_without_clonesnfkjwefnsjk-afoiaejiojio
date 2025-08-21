//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[256];
    int line_count = 0;
    Word words[MAX_WORDS];
    int num_words = 0;

    // Read each line of the file
    while (fgets(line, sizeof(line), file)!= NULL) {
        line_count++;

        // Tokenize the line into words
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words.\n");
                fclose(file);
                return 1;
            }

            strcpy(words[num_words].word, token);
            words[num_words].count = 0;
            num_words++;

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Print the frequency of each word
    printf("Word frequency:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}