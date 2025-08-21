//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 50

// Function to tokenize the input text into individual words
int tokenize(char *text, char **words) {
    int count = 0;
    char *token = strtok(text, ",.?!;:");
    while (token!= NULL && count < MAX_WORDS) {
        if (strlen(token) >= MIN_WORD_LENGTH && strlen(token) <= MAX_WORD_LENGTH) {
            words[count] = malloc(strlen(token) + 1);
            strcpy(words[count], token);
            count++;
        }
        token = strtok(NULL, ",.?!;:");
    }
    return count;
}

// Function to classify the input text as spam or not spam
int classify(char **words, int count) {
    int spam_count = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(words[i], "viagra") == 0 || strcmp(words[i], "cialis") == 0 || strcmp(words[i], "levitra") == 0) {
            spam_count++;
        }
    }
    if (spam_count >= 2) {
        return 1; // spam
    } else {
        return 0; // not spam
    }
}

// Function to print the classification result
void print_result(int result) {
    if (result == 1) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }
}

// Main function to read input text, tokenize it, classify it, and print the result
int main() {
    char input_text[10000];
    printf("Enter input text: ");
    fgets(input_text, 10000, stdin);
    char *words[MAX_WORDS];
    int count = tokenize(input_text, words);
    int result = classify(words, count);
    print_result(result);
    return 0;
}