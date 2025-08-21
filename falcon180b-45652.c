//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a word
typedef struct {
    char *english;
    char *cat;
} Word;

// Function to load words from a file
void loadWords(FILE *fp, Word *words) {
    char line[1024];
    int count = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",");
        if (token!= NULL) {
            words[count].english = strdup(token);
            token = strtok(NULL, ",");
            if (token!= NULL) {
                words[count].cat = strdup(token);
                count++;
            }
        }
    }
}

// Function to translate a sentence
void translateSentence(Word *words, int wordCount, char *sentence) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < wordCount; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }
        if (i == wordCount) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Main function
int main() {
    FILE *fp;
    Word words[1000];
    int wordCount = 0;

    // Load words from file
    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error loading words file.\n");
        exit(1);
    }
    loadWords(fp, words);
    fclose(fp);

    // Translate sentences
    char sentence[1024];
    while (fgets(sentence, sizeof(sentence), stdin)!= NULL) {
        translateSentence(words, wordCount, sentence);
    }

    return 0;
}