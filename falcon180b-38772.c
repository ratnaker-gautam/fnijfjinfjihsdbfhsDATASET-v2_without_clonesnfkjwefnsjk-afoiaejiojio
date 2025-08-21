//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

// Function prototypes
void count_words(char* text);
void remove_punctuations(char* text);
int is_punctuation(char c);

int main() {
    char text[1000];
    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);
    remove_punctuations(text);
    count_words(text);
    return 0;
}

// Function to count the number of words in the given text
void count_words(char* text) {
    char* token = strtok(text, " ");
    int word_count = 0;
    while (token!= NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }
    printf("Total number of words: %d\n", word_count);
}

// Function to remove all punctuations from the given text
void remove_punctuations(char* text) {
    int i = 0;
    while (i < strlen(text)) {
        if (is_punctuation(text[i])) {
            strcpy(text+i, text+i+1);
        } else {
            i++;
        }
    }
}

// Function to check if the given character is a punctuation
int is_punctuation(char c) {
    if (c == '.' || c == ',' || c == ';' || c == ':' || c == '!' || c == '?' || c == '-' || c == '(' || c == ')' || c == '"' || c == '\'') {
        return 1;
    } else {
        return 0;
    }
}