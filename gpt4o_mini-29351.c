//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ASCII_MAX 127
#define ASCII_MIN 32
#define WIDTH 80
#define HEIGHT 25

void print_ascii_art(char c);
void generate_ascii_art(const char *input);
void draw_border();
void clear_screen();
void to_uppercase(char *str);

int main() {
    char input[WIDTH];

    clear_screen();
    draw_border();

    printf("Enter a string (max %d characters):\n", WIDTH - 2);
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    to_uppercase(input);
    generate_ascii_art(input);
    
    draw_border();
    return 0;
}

void print_ascii_art(char c) {
    c = toupper(c);
    
    switch(c) {
        case 'A':
            printf("   /\\   \n  /  \\  \n / /\\ \\ \n/ ____ \\ \n/_/    \\_\\\n");
            break;
        case 'B':
            printf(" ____  \n| __ ) \n|  _ \\ \n| |_) |\n|____/ \n");
            break;
        case 'C':
            printf("  ____ \n / ___|\n| |    \n| |___ \n \\____|\n");
            break;
        case 'D':
            printf(" ____  \n|  _ \\ \n| | | |\n| |_| |\n|____/ \n");
            break;
        case 'E':
            printf(" _____ \n| ____|\n|  _|  \n| |___ \n|_____|\n");
            break;
        case 'F':
            printf(" _____ \n|  ___|\n| |_   \n|  _|  \n|_|    \n");
            break;
        case 'G':
            printf("  ____ \n / ___|\n| |  _ \n| |_| |\n \\____|\n");
            break;
        case 'H':
            printf(" _    _ \n| |  | |\n| |__| |\n|  __  |\n|_|  |_|\n");
            break;
        case 'I':
            printf(" _____ \n|_   _|\n  | |  \n  | |  \n  |_|  \n");
            break;
        case 'J':
            printf("      _ \n     | |\n     | |\n _   | |\n|_|  |_|\n");
            break;
        case 'K':
            printf(" _  __ \n| |/ / \n| ' /  \n| . \\  \n|_|\\_\\ \n");
            break;
        case 'L':
            printf(" _      \n| |     \n| |     \n| |___  \n|_____| \n");
            break;
        case 'M':
            printf(" __  __ \n|  \\/  |\n| |\\/| |\n| |  | |\n|_|  |_|\n");
            break;
        case 'N':
            printf(" _   _  \n| \\ | | \n|  \\| | \n| |\\  | \n|_| \\_| \n");
            break;
        case 'O':
            printf("  ___  \n / _ \\ \n| | | |\n| |_| |\n \\___/ \n");
            break;
        case 'P':
            printf(" ____  \n|  _ \\ \n| |_) |\n|  __/ \n|_|    \n");
            break;
        case 'Q':
            printf("  __  \n /  | \n|  | | \n|  | | \n|__| | \n");
            break;
        case 'R':
            printf(" ____  \n|  _ \\ \n| |_) |\n|  _ < \n|_| \\_\\\n");
            break;
        case 'S':
            printf(" ____  \n/ ___| \n\\___ \\ \n ___) |\n|____/ \n");
            break;
        case 'T':
            printf(" _____ \n|_   _|\n  | |  \n  | |  \n  |_|  \n");
            break;
        case 'U':
            printf(" _   _ \n| | | |\n| | | |\n| |_| |\n \\___/ \n");
            break;
        case 'V':
            printf("__     __\n\\ \\   / /\n \\ \\_/ / \n  \\   /  \n   |_|   \n");
            break;
        case 'W':
            printf(" _      _ \n| |    | |\n| |    | |\n| |____| |\n|______|_|\n");
            break;
        case 'X':
            printf("\\  /  \n \\/   \n /\\   \n/_\\   \n    \n");
            break;
        case 'Y':
            printf("\\     /\n \\   / \n  \\ /  \n   |   \n   |   \n");
            break;
        case 'Z':
            printf(" ____  \n|_   \\ \n  | |  \n  | |  \n|____| \n");
            break;
        default:
            printf("Invalid character: %c\n", c);
            break;
    }
}

void generate_ascii_art(const char *input) {
    for (size_t i = 0; i < strlen(input); ++i) {
        if (input[i] >= ASCII_MIN && input[i] < ASCII_MAX) {
            print_ascii_art(input[i]);
        }
    }
}

void draw_border() {
    printf("+");
    for (int i = 0; i < WIDTH; ++i) {
        printf("-");
    }
    printf("+\n");
}

void clear_screen() {
    printf("\033[H\033[J");
}

void to_uppercase(char *str) {
    for (size_t i = 0; i < strlen(str); ++i) {
        str[i] = toupper(str[i]);
    }
}