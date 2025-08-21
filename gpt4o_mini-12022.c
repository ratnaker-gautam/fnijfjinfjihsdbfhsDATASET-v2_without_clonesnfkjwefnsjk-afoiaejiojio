//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 256
#define MAX_OUTPUT_LENGTH 512

const char *cat_sounds[] = {
    "meow",  // Cat sound for "hello"
    "hiss",  // Cat sound for "no"
    "purr",  // Cat sound for "yes"
    "mew",   // Cat sound for "food"
    "yowl",  // Cat sound for "help"
    "growl", // Cat sound for "come here"
    "chatter"// Cat sound for "play"
};

const char *medieval_words[] = {
    "greetings", 
    "nay", 
    "aye", 
    "sustenance", 
    "aide", 
    "hither", 
    "frolic"
};

// Function to translate medieval words to cat sounds
const char* translate_to_cat(const char* text) {
    for (int i = 0; i < 7; i++) {
        if (strcmp(text, medieval_words[i]) == 0) {
            return cat_sounds[i];
        }
    }
    return "unknown sound";  // If there is no translation
}

// Function to read input text and translate it
void cat_communicator() {
    char input_text[MAX_TEXT_LENGTH];
    char output_text[MAX_OUTPUT_LENGTH];
    
    printf("Hark! Enter thy words to be translated into feline tongue: ");
    fgets(input_text, MAX_TEXT_LENGTH, stdin);
    
    // Remove newline character from the input
    input_text[strcspn(input_text, "\n")] = '\0';

    // Prepare output
    strcpy(output_text, "The cat shall say: ");
    
    // Tokenize input by spaces and translate each word
    char *word = strtok(input_text, " ");
    while (word != NULL) {
        const char *cat_sound = translate_to_cat(word);
        strcat(output_text, cat_sound);
        strcat(output_text, ", ");  // Add a comma for separation
        word = strtok(NULL, " ");
    }
    
    // Remove the last comma and space
    if (strlen(output_text) > 18) {
        output_text[strlen(output_text) - 2] = '\0';  // Remove the last comma
    }
    
    strcat(output_text, ".");
    
    printf("%s\n", output_text);
}

int main() {
    printf("===== Feline Translator of Ancient Words =====\n");
    while (1) {
        cat_communicator();
        printf("\nWould you like to translate more? (y/n): ");
        char choice;
        scanf(" %c", &choice);
        getchar(); // consume newline
        if (choice == 'n' || choice == 'N') {
            break;
        }
    }
    printf("Farewell, noble wordslinger!\n");
    return 0;
}