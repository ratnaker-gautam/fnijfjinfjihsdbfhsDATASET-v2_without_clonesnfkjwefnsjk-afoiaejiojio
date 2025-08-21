//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256
#define MAX_WORD_SIZE 32
#define MAX_WORD_COUNT 20

// Function to translate a single English word to Cat Language
char* translate_to_cat(char* word) {
    // Simple translation logic: Add 'meow' to the end of each word
    char* cat_word = (char*)malloc(sizeof(char) * (strlen(word) + 5));
    if (cat_word == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    
    sprintf(cat_word, "%s meow", word);
    return cat_word;
}

// Function to split the input sentence into words
int split_sentence(char* sentence, char words[MAX_WORD_COUNT][MAX_WORD_SIZE]) {
    int count = 0;
    char* token = strtok(sentence, " ");
    while (token != NULL && count < MAX_WORD_COUNT) {
        strncpy(words[count], token, MAX_WORD_SIZE - 1);
        words[count][MAX_WORD_SIZE - 1] = '\0';  // Ensure null termination
        count++;
        token = strtok(NULL, " ");
    }
    return count;  // Return the number of words found
}

// Function to translate an entire sentence to Cat Language
void translate_sentence(char* sentence) {
    char words[MAX_WORD_COUNT][MAX_WORD_SIZE];
    int word_count = split_sentence(sentence, words);

    printf("Your sentence in Cat Language is: ");
    for (int i = 0; i < word_count; i++) {
        char* cat_word = translate_to_cat(words[i]);
        printf("%s ", cat_word);
        free(cat_word);  // Free the allocated memory
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a sentence in English (max %d characters):\n", MAX_INPUT_SIZE - 1);
    
    // Read the input sentence from the user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character from the end of the string
        input[strcspn(input, "\n")] = '\0';  
        
        translate_sentence(input);
    } else {
        fprintf(stderr, "Error reading input!\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}