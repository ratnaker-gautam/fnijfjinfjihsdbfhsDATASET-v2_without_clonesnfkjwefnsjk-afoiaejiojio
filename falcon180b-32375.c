//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORD_LENGTH];
    int num_words = 0;
    int i;

    // Check if the user provided a filename
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    // Read each line from the file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Split the line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // Check if the word is too long
            if (strlen(token) > MAX_WORD_LENGTH - 1) {
                printf("Warning: word '%s' is too long (max length is %d)\n", token, MAX_WORD_LENGTH - 1);
            } else {
                // Increment the word count
                int j;
                for (j = 0; j < num_words; j++) {
                    if (strcmp(word_counts[j].word, token) == 0) {
                        word_counts[j].count++;
                        break;
                    }
                }
                if (j == num_words) {
                    // Add the new word to the array
                    strcpy(word_counts[num_words].word, token);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, " ");
        }
    }

    // Print the word counts
    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}