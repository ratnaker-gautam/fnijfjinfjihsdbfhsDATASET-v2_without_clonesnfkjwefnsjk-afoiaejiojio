//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 10000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    char *token;
    struct word_count words[MAX_NUM_WORDS];
    int num_words = 0;
    int i;

    // Open input file
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input file line by line
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line
        token = strtok(line, ",.?!;:\"'-");
        while (token!= NULL) {
            // Check if word is already in array
            int found = 0;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add new word to array if not found
            if (!found) {
                if (num_words >= MAX_NUM_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    return 1;
                }
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:\"'-");
        }
    }

    // Print word count results
    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(input_file);

    return 0;
}