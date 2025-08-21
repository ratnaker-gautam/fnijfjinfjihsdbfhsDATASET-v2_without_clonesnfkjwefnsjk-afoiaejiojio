//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: distributed
#include <stdio.h>
#include <string.h>

// Function to convert character to ASCII art representation
void char_to_ascii_art(char c) {
    switch (c) {
        case 'A':
        case 'a':
            printf("   /\\    \n");
            printf("  /  \\   \n");
            printf(" /____\\  \n");
            printf("/      \\ \n");
            printf("          \n");
            break;
        case 'B':
        case 'b':
            printf(" _____   \n");
            printf("|     |  \n");
            printf("|_____|  \n");
            printf("|     |  \n");
            printf("|_____|  \n");
            break;
        case 'C':
        case 'c':
            printf("  ____   \n");
            printf(" /      \\ \n");
            printf("|        \n");
            printf(" \\_____/ \n");
            printf("          \n");
            break;
        case 'D':
        case 'd':
            printf(" _____   \n");
            printf("|     |  \n");
            printf("|     |  \n");
            printf("|_____\\  \n");
            printf("          \n");
            break;
        case 'E':
        case 'e':
            printf(" _____   \n");
            printf("|       \n");
            printf("|____   \n");
            printf("|       \n");
            printf("|_____|  \n");
            break;
        case 'F':
        case 'f':
            printf(" _____   \n");
            printf("|       \n");
            printf("|____   \n");
            printf("|       \n");
            printf("|       \n");
            break;
        // Add more characters here as needed
        default:
            printf("Character %c not supported!\n", c);
            break;
    }
}

// Function to print ASCII art for a whole string
void print_ascii_art(const char *str) {
    for (int i = 0; i < strlen(str); i++) {
        printf("\n");             // Add a newline for separation
        char_to_ascii_art(str[i]); // Call the conversion function
    }
}

// Main function to drive the program
int main() {
    char input[100];

    printf("Enter a string to convert to ASCII art: ");
    fgets(input, sizeof(input), stdin); // Read a line of input
    input[strcspn(input, "\n")] = 0; // Remove the newline character

    printf("\nYour ASCII Art Representation:\n");
    print_ascii_art(input); // Print ASCII art for input string

    return 0;
}