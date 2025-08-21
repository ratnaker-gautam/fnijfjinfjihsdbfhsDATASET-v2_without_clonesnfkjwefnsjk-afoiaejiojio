//Falcon-180B DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[256];
    char word[MAX_WORD_LENGTH];
    int word_length;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open input file for reading
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read input file line by line
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        // Initialize word count for each word to 0
        for (i = 0; i < num_words; i++) {
            word_counts[i].count = 0;
        }
        num_words = 0;

        // Tokenize line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert word to lowercase
            strcpy(word, token);
            for (word_length = 0; word_length < strlen(word); word_length++) {
                word[word_length] = tolower(word[word_length]);
            }

            // Check if word is already in word_counts array
            int found = 0;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    found = 1;
                    word_counts[i].count++;
                    break;
                }
            }

            // If word is not found, add it to array
            if (!found) {
                if (num_words < MAX_WORDS) {
                    strcpy(word_counts[num_words].word, word);
                    word_counts[num_words].count++;
                    num_words++;
                }
            }

            token = strtok(NULL, ",.?!;:");
        }

        // Print word counts for line
        printf("Line %d:\n", num_words);
        for (i = 0; i < num_words; i++) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
        printf("\n");
    }

    // Close input file
    fclose(input_file);

    return 0;
}