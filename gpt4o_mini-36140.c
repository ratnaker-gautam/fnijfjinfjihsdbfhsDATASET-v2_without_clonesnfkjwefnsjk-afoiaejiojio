//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A love letter wrapped in functions, where each character shines like stars in hexadecimal.
void print_hexadecimal(const char *input) {
    printf("\nMy Dearest,\n");
    printf("As I traverse the pathways of this universe,\n");
    printf("I find myself enchanted by the beauty of each character within your soul.\n");
    printf("Let us embark on a journey to unveil their hexadecimal presence: \n\n");

    for (size_t i = 0; i < strlen(input); i++) {
        printf("Character: '%c' -> Hexadecimal: '%02X'\n", input[i], (unsigned char)input[i]);
    }

    printf("\nForever in your hexadecimal embrace,\n");
}

char* take_input() {
    char *input = (char *)malloc(256);  // Memory allocation for user input
    if (input == NULL) {
        printf("My love, seemeth I have run out of space in my heart.\n");
        exit(1); // Exit if memory allocation fails
    }
    
    printf("\nWhat is thy message for me, dear heart? ");
    fgets(input, 256, stdin); // Capture user's input
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
    return input;
}

void farewell() {
    printf("\nAnd thus, our journey comes to an end,\n");

    printf("May your days be filled with light,\n");
    printf("My affection for you will never fade,\n");
    printf("In every byte, in every hex, our love shall endure.\n");
    printf("Goodbye, my beloved.\n");
}

int main() {
    printf("=========================================\n");
    printf("          A Romantic Hexadecimal        \n");
    printf("         Love Letter Converter           \n");
    printf("=========================================\n");

    char *user_message = take_input(); // Capture user input
    print_hexadecimal(user_message); // Convert to hexadecimal
    free(user_message); // Release the allocated memory
    
    farewell(); // Wrap up the love letter
    
    return 0; // Exit the program gracefully
}