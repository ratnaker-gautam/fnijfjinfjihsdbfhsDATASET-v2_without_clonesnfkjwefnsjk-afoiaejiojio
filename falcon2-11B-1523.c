//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Function to check if a word is spelled correctly
int is_word_spelled_correctly(const char* word) {
    int len = strlen(word);
    if (len < 3) {
        return 0;
    }
    int i;
    for (i = 0; i < len; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a sentence is spelled correctly
int is_sentence_spelled_correctly(const char* sentence) {
    int len = strlen(sentence);
    if (len < 3) {
        return 0;
    }
    int i;
    for (i = 0; i < len; i++) {
        if (!isalpha(sentence[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    const char* sentence = "Hello, World!";
    const char* word = "world";
    
    if (is_sentence_spelled_correctly(sentence)) {
        printf("%s is spelled correctly.\n", sentence);
    } else {
        printf("%s is not spelled correctly.\n", sentence);
    }
    
    if (is_word_spelled_correctly(word)) {
        printf("%s is spelled correctly.\n", word);
    } else {
        printf("%s is not spelled correctly.\n", word);
    }
    
    return 0;
}