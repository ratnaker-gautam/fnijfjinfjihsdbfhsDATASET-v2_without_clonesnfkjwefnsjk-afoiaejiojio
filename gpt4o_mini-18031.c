//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

void printA() {
    printf("    A    \n");
    printf("   A A   \n");
    printf("  AAAAA  \n");
    printf(" A     A \n");
    printf("A       A\n");
}

void printB() {
    printf("BBBBBB   \n");
    printf("B     B  \n");
    printf("BBBBBB   \n");
    printf("B     B  \n");
    printf("BBBBBB   \n");
}

void printC() {
    printf(" CCCCCC  \n");
    printf("C        \n");
    printf("C        \n");
    printf("C        \n");
    printf(" CCCCCC  \n");
}

// Define other character printing functions here
void printD() {
    printf("DDDDDD   \n");
    printf("D     D  \n");
    printf("D     D  \n");
    printf("D     D  \n");
    printf("DDDDDD   \n");
}

void printE() {
    printf("EEEEEEE  \n");
    printf("E        \n");
    printf("EEEEEEE  \n");
    printf("E        \n");
    printf("EEEEEEE  \n");
}

void printCharacter(char c) {
    switch(c) {
        case 'A': printA(); break;
        case 'B': printB(); break;
        case 'C': printC(); break;
        case 'D': printD(); break;
        case 'E': printE(); break;
        // Add other cases for more characters
        default:
            printf("Unsupported Character: %c\n", c);
            break;
    }
}

void printArt(const char* input) {
    for (int i = 0; i < strlen(input); i++) {
        printCharacter(input[i]);
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to Text to ASCII Art Generator!\n");
    printf("Please enter a string (max %d characters): ", MAX_INPUT_LENGTH);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    
    // Remove newline character from fgets
    input[strcspn(input, "\n")] = 0;

    printf("\nHere is your ASCII Art:\n\n");
    printArt(input);

    return 0;
}