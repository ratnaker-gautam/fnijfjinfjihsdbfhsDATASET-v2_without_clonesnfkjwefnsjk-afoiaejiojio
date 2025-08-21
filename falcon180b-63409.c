//Falcon-180B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_NUM_WORDS 1000

// Function to remove punctuation from a string
void removePunctuation(char* input) {
    int i = 0;
    int j = 0;
    while (input[i]) {
        if (!isalnum(input[i])) {
            input[j++] = input[i];
        }
        i++;
    }
    input[j] = '\0';
}

// Function to count the number of words in a sentence
int countWords(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, ",.!?;:");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.!?;:");
    }
    return count;
}

// Function to print the longest sentence in a text file
void printLongestSentence(char* filename) {
    FILE* fp;
    char sentence[MAX_SENTENCE_LENGTH];
    int sentenceLength = 0;
    int longestSentenceLength = 0;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }
    while (fgets(sentence, MAX_SENTENCE_LENGTH, fp)) {
        removePunctuation(sentence);
        if (strlen(sentence) > longestSentenceLength) {
            longestSentenceLength = strlen(sentence);
        }
    }
    rewind(fp);
    while (fgets(sentence, MAX_SENTENCE_LENGTH, fp)) {
        removePunctuation(sentence);
        if (strlen(sentence) == longestSentenceLength) {
            printf("%s", sentence);
        }
    }
    fclose(fp);
}

int main() {
    printLongestSentence("example.txt");
    return 0;
}