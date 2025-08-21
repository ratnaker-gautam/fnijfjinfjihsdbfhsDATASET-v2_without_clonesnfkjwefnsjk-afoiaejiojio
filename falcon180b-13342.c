//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

struct word_count {
    char word[MAX_LINE_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    struct word_count words[100];
    int num_words = 0;
    int i, j;

    // Open input file
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    // Read in lines
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        char *token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            // Check if word is already in array
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    // If word is already in array, increment count
                    words[i].count++;
                    break;
                }
            }
            // If word is not in array, add it
            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            // Get next token
            token = strtok(NULL, " \t\n\r");
        }
    }

    // Sort words by count
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                strcpy(words[i].word, words[j].word);
                words[i].count = words[j].count;
                strcpy(words[j].word, words[i].word);
                words[j].count = words[i].count;
            }
        }
    }

    // Print word counts
    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(input_file);

    return 0;
}