//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 256
#define MAX_TRANSLATIONS 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

Translation dictionary[MAX_TRANSLATIONS];
int translation_count = 0;

// Function to add a new translation to the dictionary
void add_translation(const char *english, const char *alien) {
    if (translation_count < MAX_TRANSLATIONS) {
        strncpy(dictionary[translation_count].english, english, MAX_WORD_LENGTH);
        strncpy(dictionary[translation_count].alien, alien, MAX_WORD_LENGTH);
        translation_count++;
    } else {
        printf("Translation dictionary is full!\n");
    }
}

// Function to translate a single word
const char* translate_word(const char *word) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(dictionary[i].english, word) == 0) {
            return dictionary[i].alien;
        }
    }
    return word; // Return the original word if not found
}

// Function to translate a sentence
void translate_sentence(const char *sentence) {
    char *token;
    char sentence_copy[MAX_SENTENCE_LENGTH];
    
    strncpy(sentence_copy, sentence, MAX_SENTENCE_LENGTH);
    
    token = strtok(sentence_copy, " ");
    while (token != NULL) {
        printf("%s ", translate_word(token));
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    // Add some sample translations to the dictionary
    add_translation("hello", "zarg");
    add_translation("world", "slith");
    add_translation("cat", "kree");
    add_translation("dog", "gral");
    add_translation("friend", "yv'tu");
    add_translation("love", "prax");
    add_translation("computer", "xitron");
    add_translation("science", "rothak");

    char input[MAX_SENTENCE_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("You can enter a sentence in English, and I will translate it to Alien language.\n");
    printf("Type 'exit' to quit the program.\n\n");

    while (1) {
        printf("Enter a sentence: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        printf("Translation: ");
        translate_sentence(input);
    }

    printf("Thank you for using the Alien Language Translator!\n");
    return 0;
}