//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function prototypes
void clean_string(char* str);
int count_words(char* str);
int count_sentences(char* str);
int count_paragraphs(char* str);
void summarize_text(char* str, int max_length);

int main() {
    char text[100000]; // Maximum length of input text
    printf("Enter some text to summarize (max 100000 characters): ");
    fgets(text, 100000, stdin); // Read input text from user

    clean_string(text); // Clean input text by removing unwanted characters

    int num_words = count_words(text);
    int num_sentences = count_sentences(text);
    int num_paragraphs = count_paragraphs(text);

    printf("Number of words: %d\n", num_words);
    printf("Number of sentences: %d\n", num_sentences);
    printf("Number of paragraphs: %d\n", num_paragraphs);

    summarize_text(text, 50); // Summarize input text to 50 characters

    printf("\nSummary:\n%s\n", text);

    return 0;
}

// Function to clean input text by removing unwanted characters
void clean_string(char* str) {
    int i, j;
    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }
    str[j] = '\0';
}

// Function to count number of words in input text
int count_words(char* str) {
    int count = 0;
    char* token = strtok(str, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to count number of sentences in input text
int count_sentences(char* str) {
    int count = 0;
    char* token = strtok(str, ".");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, ".");
    }
    return count;
}

// Function to count number of paragraphs in input text
int count_paragraphs(char* str) {
    int count = 0;
    char* token = strtok(str, "\n\r");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, "\n\r");
    }
    return count;
}

// Function to summarize input text to given length
void summarize_text(char* str, int max_length) {
    int i = 0;
    while (i < max_length && str[i]!= '\0') {
        printf("%c", str[i]);
        i++;
    }
    printf("...\n");
}