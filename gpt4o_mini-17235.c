//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STRING_LENGTH 256

// Function prototypes
void print_menu();
void translate_to_alien(const char *input, char *output);
void get_input(char *buffer);
void handle_exit();

int main() {
    char input[MAX_STRING_LENGTH];
    char output[MAX_STRING_LENGTH];
    
    while (1) {
        print_menu();
        get_input(input);
        
        if (strcmp(input, "exit") == 0) {
            handle_exit();
        } else {
            translate_to_alien(input, output);
            printf("Translated to Alien Language: %s\n\n", output);
        }
    }

    return 0;
}

// Function to print the menu
void print_menu() {
    printf("Alien Language Translator\n");
    printf("Enter a string to translate or type 'exit' to quit:\n");
}

// Function to get input from the user
void get_input(char *buffer) {
    printf("> ");
    if (fgets(buffer, MAX_STRING_LENGTH, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';  // Remove newline character
        }
    }
}

// Function to translate English to an imaginary alien language
void translate_to_alien(const char *input, char *output) {
    char alien_character_map[26] = {'Z', 'Y', 'X', 'W', 'V', 'U', 'T', 'S', 'R', 'Q', 
                                     'P', 'O', 'N', 'M', 'L', 'K', 'J', 'I', 'H', 'G', 
                                     'F', 'E', 'D', 'C', 'B', 'A'};
    
    int i = 0;

    // Translate each character
    for (i = 0; input[i] != '\0' && i < MAX_STRING_LENGTH; i++) {
        char current_char = input[i];
        
        if (current_char >= 'a' && current_char <= 'z') {
            output[i] = alien_character_map[current_char - 'a'];
        } else if (current_char >= 'A' && current_char <= 'Z') {
            output[i] = alien_character_map[current_char - 'A'] + 32; // convert to lowercase
        } else {
            output[i] = current_char; // copy non-alphabetic characters as is
        }
    }
    
    output[i] = '\0'; // Null terminate the translated string
}

// Function to handle exiting the program
void handle_exit() {
    printf("Exiting Alien Language Translator. Goodbye!\n");
    exit(0);
}