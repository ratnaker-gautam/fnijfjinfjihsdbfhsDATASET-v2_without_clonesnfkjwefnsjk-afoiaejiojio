//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

// Function to check if a string is a valid word
int is_valid_word(char *word) {
    int len = strlen(word);
    if (len < 1 || len > MAX_WORD_SIZE) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to count the frequency of a word in a line
int count_word_frequency(char *line, char *word) {
    int count = 0;
    char *token = strtok(line, " ");
    while (token!= NULL) {
        if (strcmp(token, word) == 0) {
            count++;
        }
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to sort words in alphabetical order
int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

// Main function to read input file and display word frequencies
int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }
    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            if (is_valid_word(word)) {
                int frequency = count_word_frequency(line, word);
                if (frequency > 0) {
                    printf("%s: %d\n", word, frequency);
                }
            }
            token = strtok(NULL, " ");
        }
    }
    fclose(input_file);
    return 0;
}