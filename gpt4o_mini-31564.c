//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 500
#define MAX_SUMMARY_LENGTH 200

void readFile(const char *filename, char *text);
int countWords(const char *text);
int countSentences(const char *text);
void tokenizeText(const char *text, char words[][MAX_WORD_LENGTH], int *word_count);
void calculateFrequency(char words[][MAX_WORD_LENGTH], int word_count, int *frequency);
void summarizeText(const char *text, char summary[][MAX_SUMMARY_LENGTH], int *summary_count, int frequency[]);
void printSummary(char summary[][MAX_SUMMARY_LENGTH], int summary_count);

int main() {
    char filename[100];
    char text[MAX_TEXT_LENGTH] = {0};
    char summary[MAX_SUMMARY_LENGTH][MAX_SUMMARY_LENGTH] = {0};
    int summary_count = 0;

    printf("Enter the filename to summarize: ");
    scanf("%s", filename);
    
    readFile(filename, text);
    
    int word_count = countWords(text);
    printf("Word Count: %d\n", word_count);
    
    int sentence_count = countSentences(text);
    printf("Sentence Count: %d\n", sentence_count);
    
    char words[MAX_TEXT_LENGTH][MAX_WORD_LENGTH] = {0};
    tokenizeText(text, words, &word_count);
    
    int frequency[MAX_TEXT_LENGTH] = {0};
    calculateFrequency(words, word_count, frequency);
    
    summarizeText(text, summary, &summary_count, frequency);
    
    printSummary(summary, summary_count);
    
    return 0;
}

void readFile(const char *filename, char *text) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);
}

int countWords(const char *text) {
    int count = 0;
    int inWord = 0;
    
    while (*text) {
        if (isspace(*text)) {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            count++;
        }
        text++;
    }
    
    return count;
}

int countSentences(const char *text) {
    int count = 0;
    
    while (*text) {
        if (*text == '.' || *text == '!' || *text == '?') {
            count++;
        }
        text++;
    }
    
    return count;
}

void tokenizeText(const char *text, char words[][MAX_WORD_LENGTH], int *word_count) {
    char *token;
    char *text_copy = strdup(text);
    
    token = strtok(text_copy, " \n.,!?:;");
    while (token != NULL && *word_count < MAX_TEXT_LENGTH) {
        strcpy(words[*word_count], token);
        (*word_count)++;
        token = strtok(NULL, " \n.,!?:;");
    }
    
    free(text_copy);
}

void calculateFrequency(char words[][MAX_WORD_LENGTH], int word_count, int *frequency) {
    for (int i = 0; i < word_count; i++) {
        frequency[i] = 0;
        for (int j = 0; j < word_count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequency[i]++;
            }
        }
    }
}

void summarizeText(const char *text, char summary[][MAX_SUMMARY_LENGTH], int *summary_count, int frequency[]) {
    char *sentence = strtok(strdup(text), ".!?");

    while (sentence != NULL && *summary_count < MAX_SUMMARY_LENGTH) {
        int score = 0;
        char *word = strtok(sentence, " \n");
        
        while (word != NULL) {
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            
            score += frequency[strlen(word) % MAX_TEXT_LENGTH]; // Use hash as a simple frequency mapping
            word = strtok(NULL, " \n");
        }
        
        if (score > 0) {
            strcpy(summary[*summary_count], sentence);
            (*summary_count)++;
        }
        
        sentence = strtok(NULL, ".!?");
    }
}

void printSummary(char summary[][MAX_SUMMARY_LENGTH], int summary_count) {
    printf("\nSummary:\n");
    for (int i = 0; i < summary_count; i++) {
        printf("%s.\n", summary[i]);
    }
}