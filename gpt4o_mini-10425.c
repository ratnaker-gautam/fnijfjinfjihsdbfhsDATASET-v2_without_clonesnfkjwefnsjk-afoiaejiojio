//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024

// Function to convert a character to its ASCII art representation
void print_ascii_art(char c) {
    switch(tolower(c)) {
        case 'a':
            printf("    /\ \n   /  \ \n  /____\ \n /      \ \n/        \ \n");
            break;
        case 'b':
            printf("  -----  \n |     | \n |----  \n |     | \n  -----  \n");
            break;
        case 'c':
            printf("   _____ \n  /     \n |      \n  \____  \n");
            break;
        case 'd':
            printf("  -----  \n |     | \n |     | \n |     | \n  -----  \n");
            break;
        case 'e':
            printf("  -----  \n |      \n |----- \n |      \n  -----  \n");
            break;
        case 'f':
            printf("  -----  \n |      \n |----- \n |      \n |      \n");
            break;
        case 'g':
            printf("   _____ \n  /      \n |   --- \n  \_____ \n");
            break;
        case 'h':
            printf(" |     | \n |     | \n |-----| \n |     | \n |     | \n");
            break;
        case 'i':
            printf("   -----   \n     |     \n     |     \n   -----   \n");
            break;
        case 'j':
            printf("       ---  \n           |  \n |       |  \n  \____   \n");
            break;
        case 'k':
            printf(" |    / \n |  /   \n |<     \n |  \   \n |    \ \n");
            break;
        case 'l':
            printf(" |    \n |    \n |    \n |    \n |----- \n");
            break;
        case 'm':
            printf(" /\ \   /\ \n/  \ \_/  \ \n|           | \n");
            break;
        case 'n':
            printf(" |\\       \n | \\      \n |  \\__   \n |     |  \n");
            break;
        case 'o':
            printf("   _____  \n  /     \\ \n |       | \n  \\_____/ \n");
            break;
        case 'p':
            printf("  -----  \n |     | \n |-----  \n |      \n |      \n");
            break;
        case 'q':
            printf("   _____  \n  /     \\ \n |  \\__| \n  \\_____ \\ \n   \\___  \n");
            break;
        case 'r':
            printf("  -----  \n |     | \n |-----  \n |    |  \n |     | \n");
            break;
        case 's':
            printf("   -----  \n  /       \n  -----   \n       |  \n  -----   \n");
            break;
        case 't':
            printf("  -------  \n     |     \n     |     \n     |     \n     |     \n");
            break;
        case 'u':
            printf(" |     | \n |     | \n |     | \n |_____| \n");
            break;
        case 'v':
            printf(" \\       / \n  \\     /  \n   \\___/   \n");
            break;
        case 'w':
            printf(" |\\     /| \n | \\___/ |  \n |       |  \n");
            break;
        case 'x':
            printf(" \\     / \n   \\   /  \n    \\ /   \n   /   \\  \n /     \\ \n");
            break;
        case 'y':
            printf(" \\     /  \n   \\   /  \n    \\ /   \n     |    \n     |    \n");
            break;
        case 'z':
            printf("  -----  \n      /  \n     /   \n    /    \n  -----  \n");
            break;
        case ' ':
            printf("         \n         \n         \n");
            break;
        default:
            printf("Character not defined in art.\n");
            break;
    }
}

void text_to_ascii_art(const char* text) {
    int length = strlen(text);
    for (int i = 0; i < length; ++i) {
        print_ascii_art(text[i]);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter a line to convert to ASCII art, fair Verona's tales of love and strife:\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);
    
    // Remove newline character if present
    text[strcspn(text, "\n")] = 0;
    
    printf("\nBehold the art of your words:\n");
    text_to_ascii_art(text);

    return 0;
}