//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

// Structure to store words
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

// Function to split a string into words
void split(char* str, Word* words) {
    char* p = strtok(str, ",.!?;:");
    int i = 0;
    while (p!= NULL) {
        strcpy(words[i].word, p);
        words[i].count = 1;
        i++;
        p = strtok(NULL, ",.!?;:");
    }
}

// Function to translate a sentence
void translate(char* sentence, Word* words) {
    char* p = strtok(sentence, ",.!?;:");
    while (p!= NULL) {
        int i = 0;
        while (i < MAX_WORDS && strcmp(words[i].word, p)!= 0) {
            i++;
        }
        if (i < MAX_WORDS) {
            words[i].count++;
        }
        p = strtok(NULL, ",.!?;:");
    }
}

// Function to print the translation
void print_translation(Word* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE* fp;
    char line[MAX_WORD_LEN];
    Word words[MAX_WORDS];

    // Open the file
    fp = fopen("sentences.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        // Split the line into words
        split(line, words);

        // Translate the sentence
        translate(line, words);
    }

    // Print the translation
    print_translation(words);

    // Close the file
    fclose(fp);

    return 0;
}