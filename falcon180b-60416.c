//Falcon-180B DATASET v1.0 Category: Text processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

int is_valid_word(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    char *token;
    int count = 0;
    int word_count = 0;
    int total_word_length = 0;

    // Read input file
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Process input file
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        count++;
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (is_valid_word(token)) {
                strcpy(word, token);
                word_count++;
                total_word_length += strlen(word);
            }
            token = strtok(NULL, " \t\r\n");
        }
    }
    fclose(input_file);

    // Write output file
    FILE *output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }
    fprintf(output_file, "Number of lines: %d\n", count);
    fprintf(output_file, "Number of words: %d\n", word_count);
    fprintf(output_file, "Total word length: %d\n", total_word_length);
    fprintf(output_file, "Average word length: %.2f\n", (float)total_word_length / word_count);
    fclose(output_file);

    return 0;
}