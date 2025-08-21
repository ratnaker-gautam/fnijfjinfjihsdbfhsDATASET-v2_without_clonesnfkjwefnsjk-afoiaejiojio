//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 32

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    WordCount words[MAX_WORD_SIZE];
    int num_words = 0;

    // Read the file line by line
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token = strtok(line, " \t\n");
        while (token!= NULL) {
            // Check if the word is already in the array
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            // If the word is not found, add it to the array
            if (i == num_words) {
                strncpy(words[num_words].word, token, MAX_WORD_SIZE - 1);
                words[num_words].word[MAX_WORD_SIZE - 1] = '\0';
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n");
        }
    }

    // Sort the array by word count in descending order
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the results
    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}