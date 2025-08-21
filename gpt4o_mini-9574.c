//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 256

// A structure to hold the translation mapping
typedef struct {
    char *cat_word;
    char *english_translation;
} Translation;

// Function to initialize the translation dictionary
void init_translation_dictionary(Translation *dictionary) {
    dictionary[0].cat_word = "MEOW";
    dictionary[0].english_translation = "Hello";

    dictionary[1].cat_word = "PURR";
    dictionary[1].english_translation = "I am happy";

    dictionary[2].cat_word = "HISS";
    dictionary[2].english_translation = "Stay away";

    dictionary[3].cat_word = "MIAW";
    dictionary[3].english_translation = "I am hungry";

    dictionary[4].cat_word = "PURRSON";
    dictionary[4].english_translation = "Cat person";

    dictionary[5].cat_word = "FURBALL";
    dictionary[5].english_translation = "Adorable";

    dictionary[6].cat_word = "NAP";
    dictionary[6].english_translation = "Sleep time";

    dictionary[7].cat_word = "CLAW";
    dictionary[7].english_translation = "Scratch that";
}

// Function to translate Cat language to English
void translate_to_english(char *input, Translation *dictionary, int dict_size) {
    int found = 0;
    printf("Cat Language: \"%s\"\n", input);
    for (int i = 0; i < dict_size; i++) {
        if (strcasecmp(input, dictionary[i].cat_word) == 0) {
            printf("Translation: \"%s\"\n", dictionary[i].english_translation);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No translation found for \"%s\"\n", input);
    }
}

int main() {
    char input[MAX_LENGTH];
    Translation dictionary[8]; // Dictionary size based on our defined translations
    init_translation_dictionary(dictionary);

    printf("Welcome to the Cat Language Translator! \n");
    printf("Enter a Cat Language word or phrase (in capitals) to translate, or type 'exit' to quit:\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character from input

        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        translate_to_english(input, dictionary, 8);
    }

    return 0;
}