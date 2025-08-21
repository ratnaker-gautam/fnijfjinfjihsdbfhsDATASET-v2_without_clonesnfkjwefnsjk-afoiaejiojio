//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

// Function to translate English to Cat Language
void translateToCatLanguage(const char *input, char *output) {
    int len = strlen(input);
    int j = 0;

    for (int i = 0; i < len; i++) {
        switch (input[i]) {
            case 'a':
            case 'A':
                strcpy(&output[j], "meow");
                j += strlen("meow");
                break;
            case 'e':
            case 'E':
                strcpy(&output[j], "purr");
                j += strlen("purr");
                break;
            case 'i':
            case 'I':
                strcpy(&output[j], "hiss");
                j += strlen("hiss");
                break;
            case 'o':
            case 'O':
                strcpy(&output[j], "meow");
                j += strlen("meow");
                break;
            case 'u':
            case 'U':
                strcpy(&output[j], "mew");
                j += strlen("mew");
                break;
            default:
                output[j++] = input[i];
                break;
        }
    }
    output[j] = '\0'; // Null terminate the output string
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 4]; // Output buffer, making it larger for growth potential

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence to translate (max %d characters):\n", MAX_LENGTH - 1);
    
    // Reading input from the user
    fgets(input, sizeof(input), stdin);

    // Removing the newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Translating to Cat Language
    translateToCatLanguage(input, output);
    
    printf("Translation in Cat Language:\n%s\n", output);
    
    return 0;
}