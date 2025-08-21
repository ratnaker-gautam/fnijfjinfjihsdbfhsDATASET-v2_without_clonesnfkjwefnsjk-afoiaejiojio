//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_SUGGESTIONS 10

// Function to compare two strings ignoring case
bool compare_strings(const char* str1, const char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int min_len = len1 < len2? len1 : len2;
    for (int i = 0; i < min_len; i++) {
        if (tolower(str1[i])!= tolower(str2[i])) {
            return false;
        }
    }
    return true;
}

// Function to get suggestions for a misspelled word
void get_suggestions(const char* word, char** suggestions, int* num_suggestions) {
    // TODO: Implement this function to use a dictionary or other method to get suggestions
}

// Function to check spelling of a word
bool check_spelling(const char* word) {
    char** suggestions = malloc(MAX_SUGGESTIONS * sizeof(char*));
    int num_suggestions = 0;
    get_suggestions(word, suggestions, &num_suggestions);
    if (num_suggestions > 0) {
        printf("Did you mean %s?\n", suggestions[0]);
        for (int i = 1; i < num_suggestions; i++) {
            printf("Or %s?\n", suggestions[i]);
        }
        return false;
    }
    return true;
}

int main() {
    char input_buffer[MAX_WORD_LENGTH];
    char* input_word;
    while (fgets(input_buffer, MAX_WORD_LENGTH, stdin)!= NULL) {
        input_word = strtok(input_buffer, ",.?!;:");
        while (input_word!= NULL) {
            if (strlen(input_word) > MAX_WORD_LENGTH) {
                printf("Word too long: %s\n", input_word);
            } else if (!isalpha(input_word[0])) {
                printf("Non-alphabetic character: %s\n", input_word);
            } else {
                if (!check_spelling(input_word)) {
                    printf("Misspelled word: %s\n", input_word);
                }
            }
            input_word = strtok(NULL, ",.?!;:");
        }
    }
    return 0;
}