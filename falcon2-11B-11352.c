//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to summarize a given text
void summarize(char* text, int max_length, int* num_words, int* num_sentences) {
    // Base case: if the text is too long, return
    if (strlen(text) > max_length) {
        *num_words = 0;
        *num_sentences = 0;
        return;
    }
    
    // Split the text into words and sentences
    *num_words += count_words(text);
    *num_sentences += count_sentences(text);
    
    // Recursive call to summarize the remaining text
    summarize(text + strlen(text), max_length - strlen(text), num_words, num_sentences);
}

// Function to count the number of words in a given text
int count_words(char* text) {
    int num_words = 0;
    char* token = strtok(text, " \t\n");
    
    while (token!= NULL) {
        num_words++;
        token = strtok(NULL, " \t\n");
    }
    
    return num_words;
}

// Function to count the number of sentences in a given text
int count_sentences(char* text) {
    int num_sentences = 0;
    char* sentence_start = strstr(text, ".");
    
    while (sentence_start!= NULL) {
        num_sentences++;
        sentence_start = strstr(sentence_start + 1, ".");
    }
    
    return num_sentences;
}

int main() {
    char text[1000];
    int max_length = 100;
    int num_words, num_sentences;
    
    printf("Enter the text to summarize: ");
    fgets(text, sizeof(text), stdin);
    
    summarize(text, max_length, &num_words, &num_sentences);
    
    printf("Summary:\n");
    printf("Words: %d\nSentences: %d\n", num_words, num_sentences);
    
    return 0;
}