//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int main() {
    FILE *inputFile;
    char inputText[1000000];
    int numSentences = 0;
    Sentence sentences[MAX_SENTENCES];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: input file not found.\n");
        return 1;
    }

    fseek(inputFile, 0, SEEK_END);
    int fileSize = ftell(inputFile);
    fseek(inputFile, 0, SEEK_SET);

    fread(inputText, fileSize, 1, inputFile);
    fclose(inputFile);

    char *token = strtok(inputText, " \n\r\t,.?!;:");
    while (token!= NULL) {
        if (strlen(token) >= MIN_SENTENCE_LENGTH) {
            int sentenceLength = strlen(token);
            if (numSentences >= MAX_SENTENCES) {
                printf("Error: too many sentences.\n");
                return 2;
            }
            sentences[numSentences].length = sentenceLength;
            strcpy(sentences[numSentences].text, token);
            numSentences++;
        }
        token = strtok(NULL, " \n\r\t,.?!;:");
    }

    printf("Original text:\n%s\n", inputText);
    printf("Number of sentences: %d\n", numSentences);

    int totalWords = 0;
    for (int i = 0; i < numSentences; i++) {
        totalWords += sentences[i].length;
    }

    double averageWordsPerSentence = (double)totalWords / numSentences;

    printf("Average words per sentence: %.2lf\n", averageWordsPerSentence);

    return 0;
}