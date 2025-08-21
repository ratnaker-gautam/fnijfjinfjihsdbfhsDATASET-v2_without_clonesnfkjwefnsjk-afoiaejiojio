//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char *token;
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open the input file
    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert the token to lowercase
            for (i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Check if the token is already in the array
            int found = 0;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add the token to the array if it's not already there
            if (!found) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close the input file
    fclose(file);

    // Sort the words by frequency
    for (i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                struct word_count temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the word count
    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}