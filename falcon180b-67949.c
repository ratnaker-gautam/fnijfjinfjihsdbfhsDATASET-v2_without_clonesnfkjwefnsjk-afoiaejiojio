//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int wordCount = 0;
    struct WordFrequency *wordFrequencyTable;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    wordFrequencyTable = (struct WordFrequency *)malloc(MAX_WORDS * sizeof(struct WordFrequency));

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        inputBuffer[strcspn(inputBuffer, "\n")] = '\0'; // Remove newline character

        char *token = strtok(inputBuffer, ",.!?;:");

        while (token!= NULL) {
            int i;

            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                    break;
                }
            }

            wordLength = strlen(token);

            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                strcpy(word, token);

                int j;
                for (j = 0; j < wordCount; j++) {
                    if (strcmp(wordFrequencyTable[j].word, word) == 0) {
                        wordFrequencyTable[j].frequency++;
                        break;
                    }
                }

                if (j == wordCount) {
                    strcpy(wordFrequencyTable[wordCount].word, word);
                    wordFrequencyTable[wordCount].frequency = 1;
                    wordCount++;
                }
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    printf("Word\tFrequency\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].frequency);
    }

    free(wordFrequencyTable);

    return 0;
}