//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define ASCII_ART_HEIGHT 6

// Function to generate ASCII art for a single character
const char* generate_ascii_art(char c) {
    switch(c) {
        case 'A': return "  /\  \n /__\\ \n|    |\n|    |\n|    |\n|____|";
        case 'B': return "|---- \n|    |\n|---- \n|    |\n|    |\n|____|";
        case 'C': return "  ____ \n /    \n|      \n|      \n \\____/";
        case 'D': return "|--  \n|   |\n|   |\n|   |\n|--|";
        case 'E': return "|---- \n|     \n|--   \n|     \n|____|";
        case 'F': return "|---- \n|     \n|--   \n|     \n|     ";
        case 'G': return "  ____ \n /   \ \n|     |\n \\__  |\n    | |";
        case 'H': return "|   |\n|---|\n|   |\n|   |\n|   |";
        case 'I': return "  /\n  | \n  | \n  | \n  \\";
        case 'J': return "    /\n    |\n    |\n|   |\n \\__|";
        case 'K': return "|   / \n|  /  \n| /   \n|\\    \n| \\   ";
        case 'L': return "|     \n|     \n|     \n|     \n|_____";
        case 'M': return "|\\   /|\n| \\_/ |\n|     |\n|     |\n|     |";
        case 'N': return "|\\    |\n| \\   |\n|  \\  |\n|   \\ |\n|    \\|";
        case 'O': return "  __  \n /  \\ \n|    |\n|    |\n \\__/ ";
        case 'P': return "|---  \n|   |\n|---  \n|     \n|     ";
        case 'Q': return "  __  \n /  \\ \n|  | | \n\\__/| |\n    \\_\\";
        case 'R': return "|---  \n|   |\n|---  \n|  \\  \n|   \\ ";
        case 'S': return "  ____ \n / ___|\n \\___ \n     | |\n \\___|";
        case 'T': return "|---|\n  |  \n  |  \n  |  \n  |  ";
        case 'U': return "|    |\n|    |\n|    |\n|    |\n \\__/ ";
        case 'V': return "|    |\n|    |\n|    |\n \\  /\n  \\/ ";
        case 'W': return "| | | |\n| | | |\n| | | |\n \\   /\n  \\_/ ";
        case 'X': return "\\  /\n \\/ \n /\\ \n/  \\" ;
        case 'Y': return "|   |\n \\ /  \n  |   \n  |   \n  |   ";
        case 'Z': return "|----|\n    / \n   /  \n  /   \n|____|";
        case ' ': return "        \n        \n        \n        \n        ";
        default: return "Unknown character.";
    }
}

// Function to generate ASCII art for input string
void generate_ascii_art_for_input(const char *input) {
    for (int h = 0; h < ASCII_ART_HEIGHT; h++) {
        for (int i = 0; input[i] != '\0'; i++) {
            const char *art = generate_ascii_art(input[i]);
            char art_line[200] = { 0 };
            char *token = strtok((char *)art, "\n");
            for (int l = 0; l <= h && token != NULL; l++) {
                if (l == h) {
                    snprintf(art_line + strlen(art_line), sizeof(art_line) - strlen(art_line), "%s ", token);
                }
                token = strtok(NULL, "\n");
            }
            printf("%s", art_line);
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("🎉 Welcome to the ASCII Art Generator! 🎉\n\n");
    printf("Enter a string (max %d characters): ", MAX_INPUT_SIZE - 1);
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove trailing newline character from fgets
    input[strcspn(input, "\n")] = 0;

    printf("\nHere is your ASCII art:\n\n");
    generate_ascii_art_for_input(input);

    printf("\n✨ Thanks for using the ASCII Art Generator! ✨\n");
    return 0;
}