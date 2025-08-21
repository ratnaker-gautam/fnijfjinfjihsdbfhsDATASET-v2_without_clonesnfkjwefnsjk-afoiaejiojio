//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a character to its ASCII art representation
void printCharArt(char c) {
    switch(c) {
        case 'A':
        case 'a':
            printf("    *    \n   * *   \n  *****  \n *     * \n*       *\n");
            break;
        case 'B':
        case 'b':
            printf("******  \n*     * \n******  \n*     * \n******  \n");
            break;
        case 'C':
        case 'c':
            printf("  ***** \n *      \n*       \n *      \n  ***** \n");
            break;
        // Add cases for other characters as needed
        case 'D':
        case 'd':
            printf("******  \n*     * \n*     * \n*     * \n******  \n");
            break;
        case 'E':
        case 'e':
            printf("******  \n*       \n******  \n*       \n******  \n");
            break;
        case 'F':
        case 'f':
            printf("******  \n*       \n******  \n*       \n*       \n");
            break;
        case 'G':
        case 'g':
            printf("  ***** \n *      \n*   ****\n *     *\n  ***** \n");
            break;
        case 'H':
        case 'h':
            printf("*     * \n*     * \n******* \n*     * \n*     * \n");
            break;
        case 'I':
        case 'i':
            printf("  ***** \n    *   \n    *   \n    *   \n  ***** \n");
            break;
        case 'J':
        case 'j':
            printf("  ***** \n    *   \n    *   \n*   *   \n *****  \n");
            break;
        case 'K':
        case 'k':
            printf("*    *  \n*  *    \n*****   \n*  *    \n*   *   \n");
            break;
        case 'L':
        case 'l':
            printf("*       \n*       \n*       \n*       \n******  \n");
            break;
        case 'M':
        case 'm':
            printf("*     * \n**   ** \n* * * * \n*     * \n*     * \n");
            break;
        case 'N':
        case 'n':
            printf("*     * \n**    * \n* *   * \n*  *  * \n*    ** \n");
            break;
        case 'O':
        case 'o':
            printf("  ***** \n *     * \n*       *\n *     * \n  ***** \n");
            break;
        case 'P':
        case 'p':
            printf("******  \n*     * \n******  \n*       \n*       \n");
            break;
        case 'Q':
        case 'q':
            printf("  ***** \n *     * \n*       *\n *   *  \n  ***** \n");
            break;
        case 'R':
        case 'r':
            printf("******  \n*     * \n******  \n*   *   \n*    *  \n");
            break;
        case 'S':
        case 's':
            printf("  ***** \n *      \n  ***** \n      * \n  ***** \n");
            break;
        case 'T':
        case 't':
            printf("******* \n   *    \n   *    \n   *    \n   *    \n");
            break;
        case 'U':
        case 'u':
            printf("*     * \n*     * \n*     * \n *   *  \n  ***** \n");
            break;
        case 'V':
        case 'v':
            printf("*     * \n*     * \n *   *  \n  * *   \n   *    \n");
            break;
        case 'W':
        case 'w':
            printf("*     * \n*  *  * \n* * * * \n**   ** \n*     * \n");
            break;
        case 'X':
        case 'x':
            printf("*     * \n *   *  \n  * *   \n *   *  \n*     * \n");
            break;
        case 'Y':
        case 'y':
            printf("*     * \n *   *  \n  * *   \n   *    \n   *    \n");
            break;
        case 'Z':
        case 'z':
            printf("******* \n     *  \n    *   \n   *    \n******* \n");
            break;
        default:
            printf("Invalid character \n");
            break;
    }
}

// Function to print ASCII art for a given string
void printStringArt(const char *str) {
    for (int i = 0; i < strlen(str); i++) {
        printCharArt(str[i]);
        printf("\n");
    }
}

int main() {
    char input[256];

    // Clear screen for aesthetics
    printf("\033[H\033[J");

    // Greeting
    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter a string (max 255 characters) to convert to ASCII art:\n");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character
    input[strcspn(input, "\n")] = 0;

    printf("\nHere is your ASCII art:\n");
    printStringArt(input);

    printf("\nThank you for using the ASCII Art Generator!\n");

    return 0;
}