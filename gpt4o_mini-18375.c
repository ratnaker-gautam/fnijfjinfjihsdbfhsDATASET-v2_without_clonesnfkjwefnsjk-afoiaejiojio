//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

#define ASCII_TABLE_SIZE 128

void printASCIIArt(char *text) {
    int i, j;
    const char *asciiArt[ASCII_TABLE_SIZE][5] = {
        {'\0'}, {'\0'}, {'\0'}, {'\0'}, {'\0'}, // 0-4
        {'\0'}, {'\0'}, {'\0'}, {'\0'}, {'\0'}, // 5-9
        {'\0'}, {'\0'}, {'\0'}, {'\0'}, {'\0'}, // 10-14
        {'\0'}, {'\0'}, {'\0'}, {'\0'}, {'\0'}, // 15-19
        {"  **  ", " *  * ", " **  ", " *  * ", "  **  "}, // 20: Space
        {"  **  ", " *  * ", " *  * ", "      ", "      "}, // 21: !
        // ... Fill in more ASCII art representations for each character
        {"   ", " * ", " * ", " * ", "   "},  // 65: A
        {"   ", " ** ", " ** ", "      ", "      "}, // 66: B
        // Continue with the rest of the alphabet and symbols...
        {"   ", "   *", "   *", "   *", "  **"}, // 67: C
        // etc. for all characters until 126
        {"   ", "   *", "   *", "   *", "   *"}, // 90: Z
        // 91 to 126 left as null for simplicity
    };
    
    // Iterate through each character in the input string
    for (i = 0; i < strlen(text); i++) {
        char c = text[i];
        int index = (int)c;
        if (index < 0 || index >= ASCII_TABLE_SIZE) {
            continue; // Out of bounds check
        }
        
        // Print the corresponding ASCII art for the character
        for (j = 0; j < 5; j++) {
            if (asciiArt[index][j] != NULL) {
                printf("%s", asciiArt[index][j]);
            }
            printf("   "); // Space between letters
        }
        printf("\n"); // New line after each character
    }
}

int main() {
    char input[256];

    printf("Enter a string to convert to ASCII art: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from fgets if it exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    printf("\nASCII Art Representation:\n");
    printASCIIArt(input);

    return 0;
}