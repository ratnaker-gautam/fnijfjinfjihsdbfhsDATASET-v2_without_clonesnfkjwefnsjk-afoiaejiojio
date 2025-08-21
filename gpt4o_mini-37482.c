//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

// Function prototypes
void translateToCat(const char* input, char* output);
void printCatLanguage(const char* translated);
void handleInput();

int main() {
    printf("Welcome to the C Cat Language Translator!\n");
    printf("Enter your message, and I'll translate it into Cat Language!\n");
    handleInput();
    return 0;
}

// Function to handle user input
void handleInput() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 5]; // Just a larger buffer for output

    while (1) {
        printf("Enter a message (or type 'exit' to quit): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on EOF
        }
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Bye!\n");
            break;
        }

        translateToCat(input, output);
        printCatLanguage(output);
    }
}

// Function that translates standard language to 'Cat Language'
void translateToCat(const char* input, char* output) {
    char* catSound = "meow ";
    int len = strlen(input);
    int outputIndex = 0;
    
    for (int i = 0; i < len; i++) {
        // For vowels, translate to cat language
        if (strchr("aeiouAEIOU", input[i])) {
            int soundLength = strlen(catSound);
            for (int j = 0; j < soundLength; j++) {
                output[outputIndex++] = catSound[j];
            }
        } else {
            // For consonants or other characters, just copy it to output
            output[outputIndex++] = input[i];
        }
    }
    
    // Null-terminate the output string
    output[outputIndex] = '\0';
}

// Function to print the translated cat language
void printCatLanguage(const char* translated) {
    printf("Cat Language Translation: %s\n", translated);
}

// Function to demonstrate a cat-based pun
void catPun() {
    printf("Here's a fun cat pun for you: Why did the cat sit on the computer? "
           "Because it wanted to keep an eye on the mouse!\n");
}

void giveCatAdvice() {
    printf("Here's a piece of cat advice: Always purr when you want something!\n");
}

void motivationFromCats() {
    printf("Remember: In the wise words of a cat: 'You miss 100% of the naps you don't take.'\n");
}

// Function to demonstrate additional features (like cat jokes or advice)
void additionalFeatures() {
    char choice;
    printf("\nWould you like a cat pun, some advice, or motivation? (p/a/m) ");
    choice = getchar();
    getchar(); // to consume the newline character
    
    switch (choice) {
        case 'p':
            catPun();
            break;
        case 'a':
            giveCatAdvice();
            break;
        case 'm':
            motivationFromCats();
            break;
        default:
            printf("Okay, no extras this time!\n");
            break;
    }
}