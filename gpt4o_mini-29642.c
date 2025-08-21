//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void printHeart() {
    printf("  **     **  \n");
    printf(" *  *   *  * \n");
    printf("*    * *    *\n");
    printf("*     *     *\n");
    printf(" *           * \n");
    printf("  *         *  \n");
    printf("   *       *   \n");
    printf("     *   *     \n");
    printf("      * *      \n");
    printf("       *       \n");
}

void printLoveMessage() {
    printf("\nWelcome to the Romantic ASCII Art Generator!\n");
    printf("Please enter your text (up to 80 characters):\n");
}

void printASCIIArt(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        char ch = tolower(str[i]);
        if (ch == 'a') printf("      @      \n");
        else if (ch == 'b') printf("      |      \n");
        else if (ch == 'c') printf("     <       \n");
        else if (ch == 'd') printf("      |\\     \n");
        else if (ch == 'e') printf("     --      \n");
        else if (ch == 'f') printf("     ||      \n");
        else if (ch == 'g') printf("      (      \n");
        else if (ch == 'h') printf("      #      \n");
        else if (ch == 'i') printf("      !      \n");
        else if (ch == 'j') printf("      ;      \n");
        else if (ch == 'k') printf("      *      \n");
        else if (ch == 'l') printf("      I      \n");
        else if (ch == 'm') printf("     ^^      \n");
        else if (ch == 'n') printf("     /\\      \n");
        else if (ch == 'o') printf("      O      \n");
        else if (ch == 'p') printf("     |_      \n");
        else if (ch == 'q') printf("     `|      \n");
        else if (ch == 'r') printf("      \\      \n");
        else if (ch == 's') printf("      $      \n");
        else if (ch == 't') printf("     +-      \n");
        else if (ch == 'u') printf("     \\ /     \n");
        else if (ch == 'v') printf("      V      \n");
        else if (ch == 'w') printf("     \\|/     \n");
        else if (ch == 'x') printf("     %X      \n");
        else if (ch == 'y') printf("     \\|/     \n");
        else if (ch == 'z') printf("     --      \n");
        else if (ch == ' ') printf("\n");
        // Add more character mappings as needed
        else printf("     ?       \n");
    }
    printf("\nSending you love and smiles!\n");
}

int main() {
    char input[81];

    // Print the heart
    printHeart();
    
    // Print a love message
    printLoveMessage();

    // Get user input
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = '\0';
    
    // Print ASCII art
    printASCIIArt(input);

    return 0;
}