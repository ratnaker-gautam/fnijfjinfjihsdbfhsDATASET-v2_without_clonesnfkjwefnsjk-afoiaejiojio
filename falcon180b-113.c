//Falcon-180B DATASET v1.0 Category: Text processing ; Style: enthusiastic
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int i, j;
    struct word_count words[MAX_WORDS];

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read each line from the input file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        j = 0;
        word[0] = '\0';
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if the word is already in the word count array
            int found = 0;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not found, add it to the array
            if (!found) {
                strncpy(words[j].word, token, MAX_WORD_LENGTH - 1);
                words[j].word[MAX_WORD_LENGTH - 1] = '\0';
                words[j].count = 1;
                j++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print the word counts
    printf("Word\tCount\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    // Close the input file
    fclose(file);

    return 0;
}