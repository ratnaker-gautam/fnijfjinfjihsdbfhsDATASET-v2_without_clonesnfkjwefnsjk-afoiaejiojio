//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove punctuation from a string
void remove_punctuation(char* str) {
    int i, j;
    char* punc = ",.!? ";

    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (strchr(punc, str[i]) == NULL) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

// Function to split a string into an array of words
int split_string(char* str, char* words[]) {
    int i, j = 0;
    char* token = strtok(str, " ");

    while (token!= NULL) {
        words[j++] = token;
        token = strtok(NULL, " ");
    }
    return j;
}

// Function to generate a summary of a text
void generate_summary(char* text, int num_sentences) {
    char* words[1000];
    int num_words = split_string(text, words);

    if (num_words < num_sentences) {
        num_sentences = num_words;
    }

    printf("Summary:\n");
    for (int i = 0; i < num_sentences; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

// Main function
int main() {
    char text[1000];
    printf("Enter text to summarize:\n");
    fgets(text, 1000, stdin);

    // Remove punctuation
    remove_punctuation(text);

    // Generate summary
    int num_sentences = 5;
    generate_summary(text, num_sentences);

    return 0;
}