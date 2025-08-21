//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 100
#define MAX_WORDS 20

// Function prototypes
void to_uppercase(char *str);
void to_lowercase(char *str);
int count_words(const char *str);
void reverse_string(char *str);
void remove_special_characters(char *str);
void sort_words(char words[MAX_WORDS][MAX_STRING_LENGTH], int word_count);
void print_words_with_lengths(char *str);

int main() {
    char input[MAX_STRING_LENGTH];
    char words[MAX_WORDS][MAX_STRING_LENGTH];
    int word_count = 0;

    printf("Enter a string (max %d characters):\n", MAX_STRING_LENGTH - 1);
    fgets(input, MAX_STRING_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    printf("\nOriginal String: '%s'\n", input);
    to_uppercase(input);
    printf("Uppercase String: '%s'\n", input);

    to_lowercase(input);
    printf("Lowercase String: '%s'\n", input);
  
    remove_special_characters(input);
    printf("String without Special Characters: '%s'\n", input);
  
    word_count = count_words(input);
    printf("Word Count: %d\n", word_count);
  
    // Split string into words
    char *token = strtok(input, " ");
    while (token != NULL && word_count < MAX_WORDS) {
        strcpy(words[word_count++], token);
        token = strtok(NULL, " ");
    }

    printf("\nOriginal Words:\n");
    for (int i = 0; i < word_count; i++) {
        printf("Word %d: '%s'\n", i + 1, words[i]);
    }
  
    sort_words(words, word_count);
    printf("\nSorted Words:\n");
    for (int i = 0; i < word_count; i++) {
        printf("Sorted Word %d: '%s'\n", i + 1, words[i]);
    }

    printf("\nWords with Lengths:\n");
    print_words_with_lengths(input);
  
    printf("\nReversed String:\n");
    reverse_string(input);
    printf("%s\n", input);
  
    return 0;
}

// Function to convert string to uppercase
void to_uppercase(char *str) {
    for (; *str; str++) {
        *str = toupper((unsigned char)*str);
    }
}

// Function to convert string to lowercase
void to_lowercase(char *str) {
    for (; *str; str++) {
        *str = tolower((unsigned char)*str);
    }
}

// Function to count words in a string
int count_words(const char *str) {
    int count = 0;
    int in_word = 0;

    while (*str) {
        if (isspace((unsigned char)*str)) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
        str++;
    }
    return count;
}

// Function to reverse a string
void reverse_string(char *str) {
    int start = 0;
    int end = strlen(str) - 1;
    char temp;

    while (end > start) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

// Function to remove special characters from a string
void remove_special_characters(char *str) {
    char buffer[MAX_STRING_LENGTH];
    int j = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (isalnum((unsigned char)str[i]) || isspace((unsigned char)str[i])) {
            buffer[j++] = str[i];
        }
    }
    buffer[j] = '\0';
    strcpy(str, buffer);
}

// Function to sort words in ascending order
void sort_words(char words[MAX_WORDS][MAX_STRING_LENGTH], int word_count) {
    char temp[MAX_STRING_LENGTH];
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                strcpy(temp, words[i]);
                strcpy(words[i], words[j]);
                strcpy(words[j], temp);
            }
        }
    }
}

// Function to print each word with its length
void print_words_with_lengths(char *str) {
    char *token = strtok(str, " ");
    while (token != NULL) {
        printf("'%s' Length: %lu\n", token, strlen(token));
        token = strtok(NULL, " ");
    }
}