//Falcon-180B DATASET v1.0 Category: File handling ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    int total_words = 0;
    int unique_words = 0;
    WordCount words[MAX_TOKENS];
    int num_words = 0;
    bool ignore_punctuation = false;

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;

        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Split line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            total_words++;

            // Remove punctuation from word
            if (ignore_punctuation) {
                int len = strlen(token);
                while (len > 0 && ispunct(token[len - 1])) {
                    len--;
                    token[len] = '\0';
                }
            }

            // Check if word is unique
            bool found = false;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = true;
                    break;
                }
            }

            if (!found) {
                if (num_words >= MAX_TOKENS) {
                    printf("Error: too many unique words.\n");
                    exit(1);
                }
                strncpy(words[num_words].word, token, MAX_WORD_LENGTH);
                words[num_words].count = 1;
                num_words++;
            }

            unique_words++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Total words: %d\n", total_words);
    printf("Unique words: %d\n", unique_words);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}