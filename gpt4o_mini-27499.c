//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 256
#define MAX_WORDS 50

void to_uppercase(char *str) {
    while (*str) {
        *str = toupper(*str);
        str++;
    }
}

void to_lowercase(char *str) {
    while (*str) {
        *str = tolower(*str);
        str++;
    }
}

int split_string(const char *str, char words[MAX_WORDS][MAX_STR_LEN]) {
    int count = 0;
    char *token;
    char *str_copy = strdup(str); // Duplicate string for tokenization
    token = strtok(str_copy, " ");
    
    while (token != NULL && count < MAX_WORDS) {
        strncpy(words[count], token, MAX_STR_LEN);
        words[count][MAX_STR_LEN - 1] = '\0'; // Ensure null termination
        count++;
        token = strtok(NULL, " ");
    }
    
    free(str_copy); // Free duplicated string
    return count;   // Return the number of words found
}

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

void print_words(char words[MAX_WORDS][MAX_STR_LEN], int count) {
    printf("Words:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, words[i]);
    }
}

int main() {
    char input[MAX_STR_LEN];
    char words[MAX_WORDS][MAX_STR_LEN];
    int word_count;

    printf("Enter a sentence: ");
    fgets(input, MAX_STR_LEN, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    // Convert to uppercase
    char uppercase[MAX_STR_LEN];
    strcpy(uppercase, input);
    to_uppercase(uppercase);
    printf("\nUppercase: %s\n", uppercase);

    // Convert to lowercase
    char lowercase[MAX_STR_LEN];
    strcpy(lowercase, input);
    to_lowercase(lowercase);
    printf("Lowercase: %s\n", lowercase);

    // Split string into words
    word_count = split_string(input, words);
    print_words(words, word_count);

    // Reverse each word and print
    for (int i = 0; i < word_count; i++) {
        reverse_string(words[i]);
    }
    
    printf("\nReversed words:\n");
    print_words(words, word_count);

    return 0;
}