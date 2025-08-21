//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define MAX_WORD_SIZE 100
#define MAX_WORDS 200

typedef struct Word {
    char text[MAX_WORD_SIZE];
    int count;
} Word;

typedef struct TextAnalyzer {
    Word words[MAX_WORDS];
    int totalWords;
} TextAnalyzer;

void initializeAnalyzer(TextAnalyzer *analyzer) {
    analyzer->totalWords = 0;
}

int isUnique(char *word, TextAnalyzer *analyzer) {
    for (int i = 0; i < analyzer->totalWords; i++) {
        if (strcmp(analyzer->words[i].text, word) == 0) {
            return i; // Return the index of the existing word
        }
    }
    return -1; // Not found
}

void addWord(char *word, TextAnalyzer *analyzer) {
    int index = isUnique(word, analyzer);
    if (index != -1) {
        analyzer->words[index].count++;
    } else {
        if (analyzer->totalWords < MAX_WORDS) {
            strcpy(analyzer->words[analyzer->totalWords].text, word);
            analyzer->words[analyzer->totalWords].count = 1;
            analyzer->totalWords++;
        } else {
            printf("Error: Maximum word limit reached.\n");
        }
    }
}

void processText(char *input, TextAnalyzer *analyzer) {
    char *token;
    token = strtok(input, " \n\t,.!?");
    
    while (token != NULL) {
        // Normalize the word to lower case
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }
        addWord(token, analyzer);
        token = strtok(NULL, " \n\t,.!?");
    }
}

void displayAnalysis(TextAnalyzer *analyzer) {
    printf("\n--- Text Analysis Report ---\n");
    printf("Total unique words: %d\n", analyzer->totalWords);
    printf("Word Frequency:\n");

    for (int i = 0; i < analyzer->totalWords; i++) {
        printf("%s: %d\n", analyzer->words[i].text, analyzer->words[i].count);
    }
}

void saveAnalysisToFile(TextAnalyzer *analyzer, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "--- Text Analysis Report ---\n");
        fprintf(file, "Total unique words: %d\n", analyzer->totalWords);
        fprintf(file, "Word Frequency:\n");

        for (int i = 0; i < analyzer->totalWords; i++) {
            fprintf(file, "%s: %d\n", analyzer->words[i].text, analyzer->words[i].count);
        }

        fclose(file);
        printf("Analysis saved to %s\n", filename);
    } else {
        printf("Error: Could not open file for writing.\n");
    }
}

int main() {
    TextAnalyzer analyzer;
    initializeAnalyzer(&analyzer);

    char input[MAX_INPUT_SIZE];
    printf("Welcome to the Text Analyzer 3000! Please input your text (end with EOF e.g. Ctrl+D):\n");

    while (fgets(input, sizeof(input), stdin) != NULL) {
        processText(input, &analyzer);
    }

    displayAnalysis(&analyzer);
    saveAnalysisToFile(&analyzer, "analysis_report.txt");

    return 0;
}