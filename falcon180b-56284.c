//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 10000

struct Word_Frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j, k, frequency;
    struct Word_Frequency words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Initialize all words to 0 frequency
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].frequency = 0;
    }

    // Read in file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            }
        }

        // Tokenize line into words
        j = 0;
        while ((word[j] = strtok(line, ",.!?;:\"'"))!= NULL) {
            // Check if word is already in array
            for (k = 0; k < i; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].frequency++;
                    break;
                }
            }
            // If not, add to array
            if (k == i) {
                strcpy(words[i].word, word);
                words[i].frequency = 1;
                i++;
            }
            j++;
        }
    }

    // Print out word frequencies
    printf("Word\tFrequency\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("%s\t%d\n", words[i].word, words[i].frequency);
        }
    }

    fclose(file);
    return 0;
}