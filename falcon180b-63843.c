//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 500

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
    WordCount words[MAX_WORD_LENGTH];
} Sentence;

int main() {
    FILE *inputFile;
    char input[MAX_SENTENCE_LENGTH];
    Sentence sentence;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input file
    while (fgets(input, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        strcpy(sentence.sentence, input);
        sentence.length = strlen(sentence.sentence);

        // Tokenize sentence
        char *token = strtok(sentence.sentence, " ");
        int i = 0;
        while (token!= NULL) {
            strcpy(sentence.words[i].word, token);
            sentence.words[i].count = 1;
            i++;
            token = strtok(NULL, " ");
        }

        // Reduce sentence to unique words
        int j = 0;
        for (i = 0; i < sentence.length; i++) {
            if (isalpha(sentence.sentence[i])) {
                strcpy(sentence.words[j].word, &sentence.sentence[i]);
                j++;
            }
        }
        sentence.length = j;

        // Count word occurrences
        for (i = 0; i < sentence.length; i++) {
            for (j = 0; j < sentence.length; j++) {
                if (strcmp(sentence.words[i].word, sentence.words[j].word) == 0) {
                    sentence.words[i].count += sentence.words[j].count;
                    sentence.words[j].count = 0;
                }
            }
        }

        // Print word counts
        printf("Sentence: %s\n", sentence.sentence);
        for (i = 0; i < sentence.length; i++) {
            printf("Word: %s, Count: %d\n", sentence.words[i].word, sentence.words[i].count);
        }
        printf("\n");
    }

    // Close input file
    fclose(inputFile);
    return 0;
}