//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: careful
#include <stdio.h>
#include <string.h>

void print_ascii_art(char c) {
    switch (c) {
        case 'A':
        case 'a':
            printf("    /\ \n");
            printf("   /  \ \n");
            printf("  /____\ \n");
            printf(" /      \ \n");
            printf("/        \ \n");
            break;
        case 'B':
        case 'b':
            printf(" |-----\n");
            printf(" |    |\n");
            printf(" |----|\n");
            printf(" |    |\n");
            printf(" |____|\n");
            break;
        case 'C':
        case 'c':
            printf("   ____ \n");
            printf("  / ___| \n");
            printf(" | |     \n");
            printf(" | |___   \n");
            printf("  \____| \n");
            break;
        case 'D':
        case 'd':
            printf(" |-----\n");
            printf(" |    |\n");
            printf(" |    |\n");
            printf(" |    |\n");
            printf(" |____|\n");
            break;
        case 'E':
        case 'e':
            printf(" |-----\n");
            printf(" |     \n");
            printf(" |---- \n");
            printf(" |     \n");
            printf(" |_____| \n");
            break;
        case 'F':
        case 'f':
            printf(" |-----\n");
            printf(" |     \n");
            printf(" |---- \n");
            printf(" |     \n");
            printf(" |     \n");
            break;
        case 'G':
        case 'g':
            printf("   ____ \n");
            printf("  / ___| \n");
            printf(" | |  _  \n");
            printf(" | |_| | \n");
            printf("  \____| \n");
            break;
        case 'H':
        case 'h':
            printf(" |  |  \n");
            printf(" |  |  \n");
            printf(" |--|  \n");
            printf(" |  |  \n");
            printf(" |  |  \n");
            break;
        case 'I':
        case 'i':
            printf("   -- \n");
            printf("    |  \n");
            printf("    |  \n");
            printf("    |  \n");
            printf("   -- \n");
            break;
        case 'J':
        case 'j':
            printf("    --- \n");
            printf("      | \n");
            printf("      | \n");
            printf(" |    | \n");
            printf("  \___| \n");
            break;
        case 'K':
        case 'k':
            printf(" |  /  \n");
            printf(" | /   \n");
            printf(" | \   \n");
            printf(" |  \  \n");
            printf(" |   \ \n");
            break;
        case 'L':
        case 'l':
            printf(" |     \n");
            printf(" |     \n");
            printf(" |     \n");
            printf(" |     \n");
            printf(" |_____| \n");
            break;
        case 'M':
        case 'm':
            printf(" | \   / \n");
            printf(" |  \_/  \n");
            printf(" |       \n");
            printf(" |       \n");
            printf(" |       \n");
            break;
        case 'N':
        case 'n':
            printf(" | \  | \n");
            printf(" | \ | \n");
            printf(" |  \| \n");
            printf(" |    | \n");
            printf(" |    | \n");
            break;
        case 'O':
        case 'o':
            printf("   ____  \n");
            printf("  /    \ \n");
            printf(" |      | \n");
            printf("  \____/ \n");
            printf("          \n");
            break;
        case 'P':
        case 'p':
            printf(" |----\n");
            printf(" |    |\n");
            printf(" |---- \n");
            printf(" |     \n");
            printf(" |     \n");
            break;
        case 'Q':
        case 'q':
            printf("   ____  \n");
            printf("  /    \ \n");
            printf(" |      | \n");
            printf("  \___  \ \n");
            printf("       \ \n");
            break;
        case 'R':
        case 'r':
            printf(" |----\n");
            printf(" |    |\n");
            printf(" |---- \n");
            printf(" |   |\n");
            printf(" |    \ \n");
            break;
        case 'S':
        case 's':
            printf("   ____ \n");
            printf("  / __ |\n");
            printf(" |  | | \n");
            printf("  \___ | \n");
            printf("      |_| \n");
            break;
        case 'T':
        case 't':
            printf(" |-----\n");
            printf("    |  \n");
            printf("    |  \n");
            printf("    |  \n");
            printf("    |  \n");
            break;
        case 'U':
        case 'u':
            printf(" |    |\n");
            printf(" |    |\n");
            printf(" |    |\n");
            printf(" |    |\n");
            printf("  \___/ \n");
            break;
        case 'V':
        case 'v':
            printf(" |    |\n");
            printf(" |    |\n");
            printf(" |    |\n");
            printf("  \  / \n");
            printf("   \/ \n");
            break;
        case 'W':
        case 'w':
            printf(" |     | \n");
            printf(" |  |  | \n");
            printf(" | | | | \n");
            printf(" |     | \n");
            printf(" |     | \n");
            break;
        case 'X':
        case 'x':
            printf(" \  / \n");
            printf("  \/  \n");
            printf("  /\  \n");
            printf(" /  \ \n");
            printf("/    \n");
            break;
        case 'Y':
        case 'y':
            printf(" |    |\n");
            printf(" |    |\n");
            printf("  \  / \n");
            printf("   \/ \n");
            printf("    |  \n");
            break;
        case 'Z':
        case 'z':
            printf(" |-----\n");
            printf("    /  \n");
            printf("   /   \n");
            printf("  /    \n");
            printf(" |_____| \n");
            break;
        default:
            printf("Character not supported for ASCII art: %c\n", c);
    }
}

void print_text_to_ascii(const char *text) {
    for (int i = 0; i < strlen(text); i++) {
        print_ascii_art(text[i]);
        printf("\n");
    }
}

int main() {
    char text[256];

    printf("Enter text to convert to ASCII art: ");
    fgets(text, sizeof(text), stdin);

    // Remove trailing newline from fgets
    text[strcspn(text, "\n")] = 0;

    print_text_to_ascii(text);

    return 0;
}