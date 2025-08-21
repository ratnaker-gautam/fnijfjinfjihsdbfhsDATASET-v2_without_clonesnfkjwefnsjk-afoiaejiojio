//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

typedef struct {
    char *text;
    int length;
} Sentence;

int main() {
    FILE *inputFile;
    char inputText[MAX_SENTENCE_LENGTH];
    int numSentences = 0;
    Sentence sentences[MAX_SENTENCES];

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read input file and store sentences in array
    while (fgets(inputText, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        if (strlen(inputText) >= MIN_SENTENCE_LENGTH) {
            sentences[numSentences].text = malloc(strlen(inputText) + 1);
            strcpy(sentences[numSentences].text, inputText);
            sentences[numSentences].length = strlen(inputText);
            numSentences++;
        }
    }

    // Close input file
    fclose(inputFile);

    // Sort sentences by length
    for (int i = 0; i < numSentences - 1; i++) {
        for (int j = i + 1; j < numSentences; j++) {
            if (sentences[i].length > sentences[j].length) {
                Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }

    // Summarize sentences
    int totalLength = 0;
    for (int i = 0; i < numSentences; i++) {
        if (totalLength + sentences[i].length <= MAX_SENTENCE_LENGTH) {
            totalLength += sentences[i].length;
            printf("%s ", sentences[i].text);
        } else {
            break;
        }
    }

    printf("\n");

    // Free memory
    for (int i = 0; i < numSentences; i++) {
        free(sentences[i].text);
    }

    return 0;
}