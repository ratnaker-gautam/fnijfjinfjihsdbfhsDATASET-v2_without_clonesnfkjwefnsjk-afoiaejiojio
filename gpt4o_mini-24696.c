//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: accurate
#include <stdio.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

// Function to convert a character to its ASCII art representation
void charToASCIIArt(char c, char *art) {
    switch (c) {
        case 'A':
        case 'a':
            strcpy(art, "   /\ \n  /  \\\n /____\\\n|      |\n|  ()  |\n");
            break;
        case 'B':
        case 'b':
            strcpy(art, "|\"\"\"|  \n|   |  \n|\"\"\"|  \n|   |  \n|___|  \n");
            break;
        case 'C':
        case 'c':
            strcpy(art, "  ___  \n / __| \n| (__  \n \\___| \n");
            break;
        case 'D':
        case 'd':
            strcpy(art, "|\"\"\"|  \n|   |  \n|   |  \n|   |  \n|___|  \n");
            break;
        case 'E':
        case 'e':
            strcpy(art, "|\"\"\"|  \n|__  | \n|\"\"\"|  \n|    |  \n|____|  \n");
            break;
        case 'F':
        case 'f':
            strcpy(art, "|\"\"\"|  \n|__  | \n|\"\"\"|  \n|    |  \n|    |  \n");
            break;
        case 'G':
        case 'g':
            strcpy(art, "  ___  \n / __| \n| (__  \n \\__|  \n");
            break;
        case 'H':
        case 'h':
            strcpy(art, "|  | |  \n|  | |  \n|__| |__|\n|  | |  |\n|  | |  |\n");
            break;
        case 'I':
        case 'i':
            strcpy(art, "  _  \n | | \n | | \n | | \n |_| \n");
            break;
        case 'J':
        case 'j':
            strcpy(art, "     _   \n    | |  \n    | |  \n|   | |  \n \\__/|   \n");
            break;
        case 'K':
        case 'k':
            strcpy(art, "|\\  |  \n| \\ |  \n|  \\/  \n|    | \n|    | \n");
            break;
        case 'L':
        case 'l':
            strcpy(art, "|     \n|     \n|     \n|     \n|___| \n");
            break;
        case 'M':
        case 'm':
            strcpy(art, "|\\/| |\\/|\n|  | |  |\n|  | |  |\n|  | |  |\n");
            break;
        case 'N':
        case 'n':
            strcpy(art, "|\\  |  \n| \\ |  \n|  \\|  \n|   |  \n|   |  \n");
            break;
        case 'O':
        case 'o':
            strcpy(art, "    ___   \n   / _ \\  \n  | (_) | \n   \\___/  \n");
            break;
        case 'P':
        case 'p':
            strcpy(art, "|\"\"\"|  \n|__  | \n|\"\"\"|  \n|    |  \n|    |  \n");
            break;
        case 'Q':
        case 'q':
            strcpy(art, "  __  \n /  \\ \n|    |\n \\__\\|\n    \n");
            break;
        case 'R':
        case 'r':
            strcpy(art, "|\"\"\"|  \n|   |  \n|\"\"|  \n|   |  \n|   |  \n");
            break;
        case 'S':
        case 's':
            strcpy(art, "  ___  \n / __| \n| (__  \n \\___| \n");
            break;
        case 'T':
        case 't':
            strcpy(art, "|\"\"\"|  \n  | |   \n  | |   \n  | |   \n  | |   \n");
            break;
        case 'U':
        case 'u':
            strcpy(art, "|    |  \n|    |  \n|    |  \n|    |  \n|____|  \n");
            break;
        case 'V':
        case 'v':
            strcpy(art, "|    |  \n|    |  \n|    |  \n \\  /   \n  \\/    \n");
            break;
        case 'W':
        case 'w':
            strcpy(art, "|    |  \n|    |  \n| /\\ |  \n| /\\ |  \n");
            break;
        case 'X':
        case 'x':
            strcpy(art, "|\\/|  \n|  |  \n|  |  \n|  |  \n|  |  \n");
            break;
        case 'Y':
        case 'y':
            strcpy(art, "|\\/|  \n|  |  \n|  |  \n|  |  \n|  |  \n");
            break;
        case 'Z':
        case 'z':
            strcpy(art, "|\"\"\"|  \n|__  | \n|\"\"\"|  \n    |  \n");
            break;
        case ' ':
            strcpy(art, "\n");
            break;
        default:
            strcpy(art, "?");
            break;
    }
}

// Function to print ASCII art for a given string
void printASCIIArt(const char *input) {
    char art[200];  // Buffer for storing ASCII art for a single character
    for (int i = 0; i < strlen(input); i++) {
        charToASCIIArt(input[i], art);
        printf("%s", art);
    }
}

int main() {
    char input[MAX_STRING_LENGTH];

    printf("Enter a string (maximum %d characters): ", MAX_STRING_LENGTH - 1);
    fgets(input, MAX_STRING_LENGTH, stdin);

    // Remove the newline character if present
    input[strcspn(input, "\n")] = 0;

    printf("\nASCII Art Representation:\n");
    printASCIIArt(input);

    return 0;
}