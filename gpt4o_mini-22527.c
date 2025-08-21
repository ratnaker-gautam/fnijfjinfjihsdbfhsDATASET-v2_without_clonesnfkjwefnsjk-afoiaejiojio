//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 256

// Function to translate a single word
const char* translate_word(const char* word) {
    if (strcmp(word, "hello") == 0) {
        return "meowlo";
    } else if (strcmp(word, "cat") == 0) {
        return "feline";
    } else if (strcmp(word, "dog") == 0) {
        return "bark";
    } else if (strcmp(word, "food") == 0) {
        return "munchies";
    } else if (strcmp(word, "sleep") == 0) {
        return "nap";
    } else if (strcmp(word, "play") == 0) {
        return "pounce";
    } else if (strcmp(word, "friend") == 0) {
        return "pawtner";
    } else if (strcmp(word, "love") == 0) {
        return "purr";
    } else if (strcmp(word, "happy") == 0) {
        return "purrfect";
    } else {
        return word; // If no translation exists, return the original word
    }
}

// Function to translate a sentence into Cat Language
void translate_sentence(const char* sentence, char* translated_sentence) {
    char word[MAX_WORD_LENGTH];
    int index = 0, j = 0;

    for (int i = 0; ; i++) {
        if (sentence[i] == ' ' || sentence[i] == '\0') {
            word[index] = '\0'; // Null-terminate the current word
            const char* translated_word = translate_word(word);
            strcpy(&translated_sentence[j], translated_word);
            j += strlen(translated_word);
            if (sentence[i] == ' ') {
                translated_sentence[j++] = ' '; // Add space if not end of sentence
            } else {
                break; // End of sentence reached
            }
            index = 0; // Reset index for the next word
        } else {
            word[index++] = sentence[i]; // Build the word character by character
        }
    }
    translated_sentence[j] = '\0'; // Null-terminate the translated sentence
}

int main() {
    char input_sentence[MAX_SENTENCE_LENGTH];
    char translated_sentence[MAX_SENTENCE_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (max %d characters):\n", MAX_SENTENCE_LENGTH - 1);
    
    // Get input from the user
    fgets(input_sentence, sizeof(input_sentence), stdin);
    
    // Remove newline character, if present
    input_sentence[strcspn(input_sentence, "\n")] = 0;
    
    // Translate the sentence
    translate_sentence(input_sentence, translated_sentence);
    
    // Display the translated sentence
    printf("Translated to Cat Language: %s\n", translated_sentence);

    return 0;
}