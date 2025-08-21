//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int main() {
    FILE *file;
    char line[1000];
    char *word;
    int i, j, len;
    Word words[MAX_WORDS];

    // Initialize all words to 0
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
        strcpy(words[i].word, "");
    }

    // Open the file
    file = fopen("text.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        // Convert line to lowercase
        for (j = 0; line[j]!= '\0'; j++) {
            if (isalpha(line[j])) {
                line[j] = tolower(line[j]);
            }
        }
        // Tokenize the line
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Check if word is already in the array
            len = strlen(word);
            for (j = 0; j < i; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            // Add new word to array
            if (j == i) {
                strcpy(words[i].word, word);
                words[i].count = 1;
                i++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Print the results
    printf("Word\tCount\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    // Close the file
    fclose(file);
    return 0;
}