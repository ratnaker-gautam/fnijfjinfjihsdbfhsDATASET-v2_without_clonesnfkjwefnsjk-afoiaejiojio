//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_LINE_LENGTH 10000

// Function to count words in a sentence
int countWords(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, ",.?!;:");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.?!;:");
    }
    return count;
}

// Function to count sentences in a line
int countSentences(char* line) {
    int count = 0;
    char* sentence = strtok(line, ".?!");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!");
    }
    return count;
}

// Function to count lines in a file
int countLines(FILE* file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to count words, sentences, and lines in a file
void analyzeFile(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    int wordCount = 0;
    int sentenceCount = 0;
    int lineCount = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lineCount++;
        char* sentence = strtok(line, ".?!");
        while (sentence!= NULL) {
            sentenceCount++;
            int wordCountInSentence = countWords(sentence);
            wordCount += wordCountInSentence;
            sentence = strtok(NULL, ".?!");
        }
    }

    printf("Total lines: %d\n", lineCount);
    printf("Total sentences: %d\n", sentenceCount);
    printf("Total words: %d\n", wordCount);

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char* filename = argv[1];
    analyzeFile(filename);

    return 0;
}