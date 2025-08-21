//Falcon-180B DATASET v1.0 Category: File handling ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    word_count_t words[100];
    int num_words = 0;
    int i;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Count the number of words in the line
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            num_words++;
            if (num_words >= 100) {
                printf("Error: too many words in line.\n");
                exit(1);
            }
            // Convert the word to lowercase and store it in the array
            strcpy(words[num_words].word, token);
            words[num_words].count = 0;
            num_words++;
            // Get the next word in the line
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Close the input file
    fclose(file);

    // Sort the words in alphabetical order
    for (i = 0; i < num_words - 1; i++) {
        int j;
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                word_count_t temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Open the output file
    file = fopen("output.txt", "w");
    if (file == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    // Write the sorted word list to the output file
    for (i = 0; i < num_words; i++) {
        fprintf(file, "%s %d\n", words[i].word, words[i].count);
    }

    // Close the output file
    fclose(file);

    return 0;
}