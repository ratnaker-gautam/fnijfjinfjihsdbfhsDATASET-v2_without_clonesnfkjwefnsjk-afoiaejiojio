//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 100
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    FILE *input_file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file line by line
    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            if (line[i] >= 'A' && line[i] <= 'Z') {
                line[i] = line[i] + 32;
            }
        }

        // Tokenize line into words
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            // Check if word is already in array
            for (j = 0; j < num_words; j++) {
                if (strcmp(token, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            // Add new word to array
            if (j == num_words) {
                words[num_words].word = strdup(token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, " \t\n\r\f\v");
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