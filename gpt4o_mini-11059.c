//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to convert a single character into Cat Language
char toCatChar(char input) {
    switch (input) {
        case 'a': return 'm'; // a becomes m
        case 'b': return 'n'; // b becomes n
        case 'c': return 'o'; // c becomes o
        case 'd': return 'p'; // d becomes p
        case 'e': return 'q'; // e becomes q
        case 'f': return 'r'; // f becomes r
        case 'g': return 's'; // g becomes s
        case 'h': return 't'; // h becomes t
        case 'i': return 'u'; // i becomes u
        case 'j': return 'v'; // j becomes v
        case 'k': return 'w'; // k becomes w
        case 'l': return 'x'; // l becomes x
        case 'm': return 'y'; // m becomes y
        case 'n': return 'z'; // n becomes z
        case 'o': return 'a'; // o becomes a
        case 'p': return 'b'; // p becomes b
        case 'q': return 'c'; // q becomes c
        case 'r': return 'd'; // r becomes d
        case 's': return 'e'; // s becomes e
        case 't': return 'f'; // t becomes f
        case 'u': return 'g'; // u becomes g
        case 'v': return 'h'; // v becomes h
        case 'w': return 'i'; // w becomes i
        case 'x': return 'j'; // x becomes j
        case 'y': return 'k'; // y becomes k
        case 'z': return 'l'; // z becomes l
        case ' ': return ' '; // space remains space
        default: return input; // default case
    }
}

// Function to translate a string into Cat Language
void translateToCat(const char *input, char *output) {
    int i = 0;
    while (input[i] != '\0') {
        output[i] = toCatChar(input[i]);
        i++;
    }
    output[i] = '\0'; // Null-terminate the output string
}

// Function to get user input in a safe way
void getInput(char *buffer, int size) {
    printf("Enter text to translate to Cat Language (max %d characters): ", size - 1);
    fgets(buffer, size, stdin); // Get input from user
    buffer[strcspn(buffer, "\n")] = '\0'; // Remove trailing newline character
}

// Main function
int main() {
    const int SIZE = 256;
    char input[SIZE];
    char translated[SIZE];

    printf("Welcome to the Cat Language Translator!\n");

    // Loop to keep translating until user decides to stop
    while (true) {
        getInput(input, SIZE); // Get input from the user
        translateToCat(input, translated); // Translate it to Cat Language
        
        // Show the result
        printf("Translated to Cat Language: %s\n\n", translated);

        // Ask if the user wants to continue
        char choice;
        printf("Do you want to translate another phrase? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear the input buffer
        if (choice != 'y' && choice != 'Y') {
            printf("Thank you for using the Cat Language Translator!\n");
            break;
        }
    }

    return 0;
}