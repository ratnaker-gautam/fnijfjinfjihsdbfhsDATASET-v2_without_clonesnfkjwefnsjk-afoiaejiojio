//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to translate a character to "Cat Language"
const char* translate_to_cat(char ch) {
    switch (ch) {
        case 'a': return "meow";
        case 'b': return "bark";
        case 'c': return "caterwaul";
        case 'd': return "dawdle";
        case 'e': return "eek";
        case 'f': return "feline";
        case 'g': return "growl";
        case 'h': return "hiss";
        case 'i': return "imeow";
        case 'j': return "jump";
        case 'k': return "kitten";
        case 'l': return "lick";
        case 'm': return "meowmeow";
        case 'n': return "nap";
        case 'o': return "oink";
        case 'p': return "purr";
        case 'q': return "quack";
        case 'r': return "roar";
        case 's': return "scratch";
        case 't': return "tweak";
        case 'u': return "uh-oh";
        case 'v': return "vocalize";
        case 'w': return "whiskers";
        case 'x': return "x-ray";
        case 'y': return "yowl";
        case 'z': return "zip";
        case ' ': return " ";   // translate space as is
        default: return "";     // unknown characters are ignored
    }
}

// Function to translate a string to "Cat Language"
void translate_string(const char* input) {
    char* translated = (char*)malloc(1000); // Allocate memory for the output
    translated[0] = '\0'; // Initialize the translated string

    for (int i = 0; i < strlen(input); i++) {
        const char* cat_word = translate_to_cat(input[i]);
        strcat(translated, cat_word);
        strcat(translated, " "); // Add a space after each translation
    }

    printf("Cat Language Translation: %s\n", translated);
    free(translated); // Free allocated memory
}

int main() {
    char input[256];

    printf("Welcome to Cat Language Translator!\n");
    printf("Enter a phrase to be translated to Cat Language: ");
    fgets(input, sizeof(input), stdin); // Read user input including spaces

    // Remove trailing newline character if present
    input[strcspn(input, "\n")] = 0;

    translate_string(input); // Call the translation function

    return 0;
}