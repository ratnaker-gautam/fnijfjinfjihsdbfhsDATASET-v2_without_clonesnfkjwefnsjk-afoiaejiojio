//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MAX_WORDS 1000

typedef struct {
    int length;
    char text[MAX_SENTENCE_LENGTH];
} Sentence;

typedef struct {
    int count;
    Sentence sentences[MAX_SENTENCES];
} Document;

int main() {
    FILE *inputFile;
    char inputText[MAX_SENTENCE_LENGTH];
    int inputLength;
    Document document;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    document.count = 0;
    while (fscanf(inputFile, "%[^\n]", inputText)!= EOF) {
        inputLength = strlen(inputText);
        if (inputLength > 0 && inputText[inputLength - 1] == '.') {
            inputText[inputLength - 1] = '\0';
            inputLength--;
        }
        if (document.count >= MAX_SENTENCES) {
            printf("Maximum number of sentences reached.\n");
            break;
        }
        document.sentences[document.count].length = inputLength;
        strcpy(document.sentences[document.count].text, inputText);
        document.count++;
    }

    fclose(inputFile);

    if (document.count == 0) {
        printf("Input file is empty.\n");
        exit(1);
    }

    int sentenceCount = 0;
    int wordCount = 0;
    char outputText[MAX_SENTENCE_LENGTH];
    outputText[0] = '\0';

    for (int i = 0; i < document.count; i++) {
        if (document.sentences[i].length > 0) {
            if (sentenceCount >= MAX_SENTENCES - 1) {
                printf("Maximum number of output sentences reached.\n");
                break;
            }
            if (document.sentences[i].length > MAX_SENTENCE_LENGTH - 1) {
                printf("Sentence is too long.\n");
                continue;
            }
            strcat(outputText, document.sentences[i].text);
            strcat(outputText, " ");
            sentenceCount++;
        }
    }

    if (sentenceCount == 0) {
        printf("No sentences found in input file.\n");
        exit(1);
    }

    outputText[strlen(outputText) - 1] = '\0';
    printf("Summary:\n%s\n", outputText);

    return 0;
}