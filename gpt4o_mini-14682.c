//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 100
#define MAX_WORDS 50

// Function prototypes
void strip_newline(char *str);
void to_uppercase(char *str);
void to_lowercase(char *str);
void reverse_string(char *str);
void count_vowels_and_consonants(const char *str, int *vowels, int *consonants);
void split_string_into_words(const char *str, char words[MAX_WORDS][MAX_STRING_LENGTH], int *word_count);
void print_words(char words[MAX_WORDS][MAX_STRING_LENGTH], int word_count);

int main() {
    char input_string[MAX_STRING_LENGTH];
    char words[MAX_WORDS][MAX_STRING_LENGTH];
    int word_count = 0, vowels = 0, consonants = 0;

    // User input
    printf("Enter a string (max %d characters): ", MAX_STRING_LENGTH - 1);
    if (fgets(input_string, MAX_STRING_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input!\n");
        return 1;
    }

    strip_newline(input_string);
    
    // String manipulations
    printf("Original string: %s\n", input_string);
    to_uppercase(input_string);
    printf("Uppercase: %s\n", input_string);
    
    to_lowercase(input_string);
    printf("Lowercase: %s\n", input_string);
    
    reverse_string(input_string);
    printf("Reversed: %s\n", input_string);

    count_vowels_and_consonants(input_string, &vowels, &consonants);
    printf("Vowels: %d, Consonants: %d\n", vowels, consonants);

    // Splitting the string into words
    split_string_into_words(input_string, words, &word_count);
    printf("Words in the string:\n");
    print_words(words, word_count);
    
    return 0;
}

void strip_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char) str[i]);
    }
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

void reverse_string(char *str) {
    int start = 0;
    int end = strlen(str) - 1;
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

void count_vowels_and_consonants(const char *str, int *vowels, int *consonants) {
    *vowels = 0;
    *consonants = 0;

    for (int i = 0; str[i]; i++) {
        if (isalpha((unsigned char) str[i])) {
            if (strchr("aeiouAEIOU", str[i])) {
                (*vowels)++;
            } else {
                (*consonants)++;
            }
        }
    }
}

void split_string_into_words(const char *str, char words[MAX_WORDS][MAX_STRING_LENGTH], int *word_count) {
    char *token;
    char temp_str[MAX_STRING_LENGTH];
    strncpy(temp_str, str, MAX_STRING_LENGTH);
    temp_str[MAX_STRING_LENGTH - 1] = '\0'; // Ensure null termination

    token = strtok(temp_str, " ");
    while (token != NULL && *word_count < MAX_WORDS) {
        strncpy(words[*word_count], token, MAX_STRING_LENGTH);
        words[*word_count][MAX_STRING_LENGTH - 1] = '\0'; // Ensure null termination
        (*word_count)++;
        token = strtok(NULL, " ");
    }
}

void print_words(char words[MAX_WORDS][MAX_STRING_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        printf("Word %d: %s\n", i + 1, words[i]);
    }
}