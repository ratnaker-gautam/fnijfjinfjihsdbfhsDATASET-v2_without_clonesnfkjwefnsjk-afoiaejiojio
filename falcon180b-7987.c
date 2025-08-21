//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define SENTENCE_SEPARATORS ".?!;:,"

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int main() {
    FILE *inputFile;
    char line[MAX_SENTENCE_LENGTH];
    int numSentences = 0;
    Sentence sentences[MAX_SENTENCES];

    // Open the input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read the input file and extract sentences
    while (fgets(line, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        line[strcspn(line, SENTENCE_SEPARATORS)] = '\0';
        strcpy(sentences[numSentences].text, line);
        sentences[numSentences].length = strlen(line);
        numSentences++;
    }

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

    // Print the summary
    printf("Summary:\n");
    for (int i = 0; i < numSentences && i < 10; i++) {
        printf("%s\n", sentences[i].text);
    }

    fclose(inputFile);
    return 0;
}