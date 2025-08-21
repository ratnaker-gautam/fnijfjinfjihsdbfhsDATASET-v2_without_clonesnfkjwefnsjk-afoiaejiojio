//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a single character to ASCII art
void print_char_ascii(char ch) {
    // ASCII art representations for characters A-Z, a-z, and 0-9
    const char *ascii_art[62] = {
        // A-Z
        "    A    \n"
        "   / \\   \n"
        "  / _ \\  \n"
        " /_/ \\_\\ \n",
        "    B    \n"
        "   | \\   \n"
        "   | /   \n"
        "   |_|   \n",
        "    C    \n"
        "   / __  \n"
        "  | |     \n"
        "   \\__  \n",
        // Add more characters here as needed ...
        // a-z
        "    a    \n"
        "  / _\\   \n"
        " | |      \n"
        "  \\__|   \n",
        "    b    \n"
        "   |\\ |  \n"
        "   |\\_|  \n"
        "   |      \n",
        // 0-9
        "   0     \n"
        "  / \\    \n"
        " |   |   \n"
        "  \\___/  \n",
        "   1     \n"
        "    |    \n"
        "    |    \n"
        "    |    \n",
        // Add more characters for 0-9 as needed ...
    };

    // Convert character to index
    if (ch >= 'A' && ch <= 'Z') {
        // ASCII value of 'A' is 65
        printf("%s", ascii_art[ch - 'A']);
    } else if (ch >= 'a' && ch <= 'z') {
        // ASCII value of 'a' is 97
        printf("%s", ascii_art[ch - 'a' + 26]);
    } else if (ch >= '0' && ch <= '9') {
        // ASCII value of '0' is 48
        printf("%s", ascii_art[ch - '0' + 52]);
    } else {
        printf("Character %c not supported for ASCII art.\n", ch);
    }
}

// Function to generate ASCII art from a string
void generate_ascii_art(const char *input) {
    for (int i = 0; i < strlen(input); i++) {
        print_char_ascii(input[i]);
        printf("\n"); // Newline between chars
    }
}

int main() {
    char input[100];

    // Prompt for user input
    printf("Enter a string (A-Z, a-z, and 0-9 only): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Generate ASCII art for the input string
    generate_ascii_art(input);
    
    return 0;
}