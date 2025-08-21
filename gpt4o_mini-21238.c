//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to translate a single word to Cat Language
const char* translate_word(const char* word) {
    if (strcmp(word, "hello") == 0) {
        return "meow";
    } else if (strcmp(word, "friend") == 0) {
        return "furry";
    } else if (strcmp(word, "food") == 0) {
        return "yum";
    } else if (strcmp(word, "play") == 0) {
        return "pounce";
    } else if (strcmp(word, "sleep") == 0) {
        return "purrr";
    } else if (strcmp(word, "love") == 0) {
        return "snuggle";
    } else {
        return "unknown";
    }
}

// Function to convert a given English phrase to Cat Language
void translate_phrase(const char* phrase) {
    char temp[100];
    int i = 0, j = 0;

    printf("Translating to Cat Language:\n");
    // Parse the phrase by spaces
    while (phrase[i] != '\0') {
        while (phrase[i] != ' ' && phrase[i] != '\0') {
            temp[j++] = phrase[i++];
        }
        temp[j] = '\0';  // Null terminate the word
        
        // Convert to lowercase before translation
        for (int k = 0; temp[k]; k++) {
            temp[k] = tolower(temp[k]);
        }

        const char* translation = translate_word(temp);
        if (strcmp(translation, "unknown") != 0) {
            printf("%s ", translation);
        } else {
            printf("%s ", temp);  // If unknown, return the original word
        }

        j = 0;   // Reset for the next word
        if (phrase[i] != '\0') {
            i++;  // Skip the space
        }
    }
    printf("\n");
}

int main() {
    char phrase[255];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a phrase in English (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(phrase, sizeof(phrase), stdin);
        
        // Remove newline character from input
        phrase[strcspn(phrase, "\n")] = 0;

        if (strcmp(phrase, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        translate_phrase(phrase);
    }

    return 0;
}