//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to translate English to Cat Language
const char* translate_to_cat_language(const char* english) {
    // Cat Language rules: 
    // Each word becomes 'Meow' + (1 to N) times where N is the length of the word.
    // Words would be separated by ' ' spaces.
    static char cat_translation[1024];
    char temp[64];
    int cat_index = 0;
    
    const char* word = strtok(strdup(english), " ");
    
    while (word != NULL) {
        int length = strlen(word);
        for (int i = 0; i < length; i++) {
            strcat(cat_translation, "Meow");
            cat_index += 4; // Length of "Meow"
            if (i < length - 1) strcat(cat_translation, " "); // Space between Meows
        }
        strcat(cat_translation, " "); // Space between words
        word = strtok(NULL, " ");
    }
    
    // Trim extra space from the end
    if (strlen(cat_translation) > 0) {
        cat_translation[strlen(cat_translation) - 1] = '\0';
    }
    
    return cat_translation;
}

// Function to read user input
void get_user_input(char* buffer, int size) {
    printf("Please enter a sentence to translate into Cat Language: ");
    fgets(buffer, size, stdin);
    
    // Remove newline character from fgets
    buffer[strcspn(buffer, "\n")] = 0;
}

// Main program
int main() {
    char input[512];
    char* translation;

    printf("Welcome to the Cat Language Translator!\n");
    printf("Translate your sentences into the charming 'Meow' language! \n");
    
    while (1) {
        get_user_input(input, sizeof(input));
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Meow you later!\n");
            break;
        }

        // Reset cat_translation for the new translation
        char cat_translation[1024] = {0};

        translation = translate_to_cat_language(input);
        printf("Cat Translation: %s\n", translation);
        printf("Want to translate another sentence? Type something or type 'exit' to leave.\n");
    }

    return 0;
}