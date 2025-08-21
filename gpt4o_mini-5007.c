//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 512

// Function to translate a single character to Cat Language
const char* translate_char(char ch) {
    switch (tolower(ch)) {
        case 'a': return "miau";
        case 'b': return "meow";
        case 'c': return "purrr";
        case 'd': return "hiss";
        case 'e': return "nyan";
        case 'f': return "purr";
        case 'g': return "meowza";
        case 'h': return "prrr";
        case 'i': return "yowl";
        case 'j': return "snarl";
        case 'k': return "claw";
        case 'l': return "tail";
        case 'm': return "mew";
        case 'n': return "pounce";
        case 'o': return "meowty";
        case 'p': return "fuzzy";
        case 'q': return "whisker";
        case 'r': return "stretch";
        case 's': return "scratch";
        case 't': return "purrs";
        case 'u': return "cuddle";
        case 'v': return "purrito";
        case 'w': return "whisk";
        case 'x': return "scratchy";
        case 'y': return "yawl";
        case 'z': return "nap";
        default: return "";
    }
}

// Function to translate the input string to Cat Language
void translate_to_cat_language(const char *input, char *output) {
    output[0] = '\0'; // Initialize output string

    for (int i = 0; i < strlen(input); i++) {
        const char* translated = translate_char(input[i]);
        strcat(output, translated);
        
        // Adding a space for clarity between words
        if (translated[0] != '\0' && input[i + 1] != '\0') {
            strcat(output, " ");
        }
    }
}

// Main function
int main() {
    char input[MAX_LEN];
    char output[MAX_LEN * 5]; // Large enough buffer for translation

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (up to %d characters):\n", MAX_LEN - 1);

    // Read input from the user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Translate to Cat Language
        translate_to_cat_language(input, output);

        // Display the translated sentence
        printf("In Cat Language: %s\n", output);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}