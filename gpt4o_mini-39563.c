//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_WORDS 100

// Function to split a string into words
int split_string(const char *str, char words[MAX_WORDS][MAX_LENGTH]) {
    int count = 0;
    char *token;
    char *str_copy = strdup(str);

    token = strtok(str_copy, " ");
    while (token != NULL && count < MAX_WORDS) {
        strncpy(words[count], token, MAX_LENGTH - 1);
        words[count][MAX_LENGTH - 1] = '\0'; // Ensure null-termination
        count++;
        token = strtok(NULL, " ");
    }
    
    free(str_copy);
    return count;
}

// Function to reverse a string
void reverse_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to print the words and their reversed versions
void print_reversed_words(char words[MAX_WORDS][MAX_LENGTH], int word_count) {
    printf("Reversed Words:\n");
    for (int i = 0; i < word_count; i++) {
        char reversed[MAX_LENGTH];
        strncpy(reversed, words[i], MAX_LENGTH);
        reverse_string(reversed);
        printf("%s -> %s\n", words[i], reversed);
    }
}

// Function to count vowels and consonants in a word
void count_vowels_consonants(const char *word, int *vowels, int *consonants) {
    *vowels = 0;
    *consonants = 0;
    char lower_word[MAX_LENGTH];

    // Convert to lower case
    for (int i = 0; i < strlen(word); i++) {
        lower_word[i] = tolower(word[i]);
    }
    lower_word[strlen(word)] = '\0'; // Null-terminate

    for (int i = 0; lower_word[i] != '\0'; i++) {
        if ((lower_word[i] >= 'a' && lower_word[i] <= 'z')) {
            if (lower_word[i] == 'a' || lower_word[i] == 'e' || 
                lower_word[i] == 'i' || lower_word[i] == 'o' || 
                lower_word[i] == 'u') {
                (*vowels)++;
            } else {
                (*consonants)++;
            }
        }
    }
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char words[MAX_WORDS][MAX_LENGTH];
    int word_count;
    
    printf("Enter a string (max %d characters):\n", MAX_LENGTH - 1);
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    // Remove newline character from input if present
    input[strcspn(input, "\n")] = '\0';

    // Split the input string into words
    word_count = split_string(input, words);
    if (word_count == 0) {
        printf("No words to process.\n");
        return 0;
    }

    // Print the reversed words
    print_reversed_words(words, word_count);

    // Count vowels and consonants for each word
    printf("\nVowel and Consonant Counts:\n");
    for (int i = 0; i < word_count; i++) {
        int vowels, consonants;
        count_vowels_consonants(words[i], &vowels, &consonants);
        printf("Word: %s | Vowels: %d, Consonants: %d\n", words[i], vowels, consonants);
    }

    return 0;
}