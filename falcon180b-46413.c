//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int num_words = 0;
    struct word_count words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word;
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            word = strtok(token, " \t\n\r\f\v");
            if (word!= NULL) {
                // Convert the word to lowercase
                for (int i = 0; i < strlen(word); i++) {
                    word[i] = tolower(word[i]);
                }
                // Check if the word is already in the array
                int found = 0;
                for (int i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        found = 1;
                        words[i].count++;
                        break;
                    }
                }
                // If the word is not found, add it to the array
                if (!found) {
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    // Sort the array by word count in descending order
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                struct word_count temp = words[i];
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

    return 0;
}