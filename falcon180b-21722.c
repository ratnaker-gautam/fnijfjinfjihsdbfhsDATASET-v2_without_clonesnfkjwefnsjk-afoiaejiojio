//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

int main() {
    int num_words = 0, num_lines = 0;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    FILE *file;

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Read in the file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_lines++;

        // Count the words in the line
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            num_words++;

            // Convert the word to lowercase
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Print the word and its frequency
            printf("%s: %d\n", word, 1);

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print the total number of words and lines
    printf("Total number of words: %d\n", num_words);
    printf("Total number of lines: %d\n", num_lines);

    fclose(file);
    return 0;
}