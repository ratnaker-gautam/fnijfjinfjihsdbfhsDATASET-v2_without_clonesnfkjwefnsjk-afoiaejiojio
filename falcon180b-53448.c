//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_LINE_LENGTH];
    WordFrequency freqTable[MAX_WORDS];
    int numWords = 0;

    // Open the input file
    file = fopen("ebook.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Remove any non-alphabetic characters from the word
            int j = 0;
            while (isalpha(token[j])) {
                word[j] = token[j];
                j++;
            }
            word[j] = '\0';

            // Check if the word is already in the frequency table
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(word, freqTable[i].word) == 0) {
                    freqTable[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not in the frequency table, add it
            if (!found) {
                if (numWords == MAX_WORDS) {
                    printf("Error: too many unique words in the ebook.\n");
                    exit(1);
                }
                strcpy(freqTable[numWords].word, word);
                freqTable[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print the frequency table
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", freqTable[i].word, freqTable[i].count);
    }

    // Close the input file
    fclose(file);

    return 0;
}