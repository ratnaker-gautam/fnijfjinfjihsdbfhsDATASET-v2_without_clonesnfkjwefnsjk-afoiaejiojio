//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: realistic
#include <stdio.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_WIDTH 100 // Max width for ASCII art
#define FONT_HEIGHT 7 // Height of each character representation

// Each character in ASCII art is represented in a 7x5 grid
const char font[MAX_CHARS][FONT_HEIGHT + 1] = {
    [65] = "  ###  \n #   # \n ##### \n #   # \n #   # \n       \n       \n", // A
    [66] = " ####  \n #   # \n ##### \n #   # \n ####  \n       \n       \n", // B
    [67] = "  ###  \n #   # \n #     \n #   # \n  ###  \n       \n       \n", // C
    [68] = " ####  \n #   # \n #   # \n #   # \n ####  \n       \n       \n", // D
    [69] = " ##### \n #     \n ##### \n #     \n ##### \n       \n       \n", // E
    [70] = " ##### \n #     \n ##### \n #     \n #     \n       \n       \n", // F
    [71] = "  ###  \n #   # \n #   ##\n #   # \n  ###  \n       \n       \n", // G
    [72] = "#   #  \n #   # \n ##### \n #   # \n #   # \n       \n       \n", // H
    [73] = " ##### \n   #   \n   #   \n   #   \n ##### \n       \n       \n", // I
    [74] = "   ### \n    #  \n    #  \n#   #  \n ####  \n       \n       \n", // J
    [75] = "#   #  \n #  #  \n ###   \n #  #  \n#   #  \n       \n       \n", // K
    [76] = "#      \n#      \n#      \n#      \n ##### \n       \n       \n", // L
    [77] = "#     #\n ## ## \n # # # \n #   # \n #   # \n       \n       \n", // M
    [78] = "#     #\n ##    #\n # #   #\n #   # \n #     #\n       \n       \n", // N
    [79] = "  ###  \n #   # \n #   # \n #   # \n  ###  \n       \n       \n", // O
    [80] = " ####  \n #   # \n ##### \n #     \n #     \n       \n       \n", // P
    [81] = "  ###  \n #   # \n #   # \n #  ## \n  ###  \n       \n       \n", // Q
    [82] = " ####  \n #   # \n ##### \n #  #  \n #   # \n       \n       \n", // R
    [83] = "  ###  \n #     \n  ###  \n     # \n  ###  \n       \n       \n", // S
    [84] = " ##### \n   #   \n   #   \n   #   \n   #   \n       \n       \n", // T
    [85] = "#   #  \n#   #  \n#   #  \n#   #  \n ###   \n       \n       \n", // U
    [86] = "#     #\n#     #\n #   # \n  # #  \n   #   \n       \n       \n", // V
    [87] = "#     #\n #   # \n # # # \n ## ## \n #     #\n       \n       \n", // W
    [88] = "#   #  \n # #   \n  #    \n # #   \n#   #  \n       \n       \n", // X
    [89] = "#     #\n  # #  \n   #   \n   #   \n   #   \n       \n       \n", // Y
    [90] = " ##### \n    #  \n   #   \n  #    \n ##### \n       \n       \n", // Z
    // Space and other characters omitted for brevity
};

void print_ascii_art(const char* input) {
    int len = strlen(input);
    char output[FONT_HEIGHT + 1][MAX_WIDTH] = { "" };

    for (int i = 0; i < FONT_HEIGHT; i++) {
        output[i][0] = '\0'; // Initialize output lines
    }

    for (int j = 0; j < len; j++) {
        char ch = input[j];
        if (ch < 0 || ch > MAX_CHARS - 1) continue; // Ignore non-printable characters
        
        const char* char_art = font[ch];
        for (int i = 0; i < FONT_HEIGHT; i++) {
            strcat(output[i], char_art + (i * (5 + 1))); // 5 characters + newline
        }
    }

    // Print the resultant ASCII art
    for (int i = 0; i < FONT_HEIGHT; i++) {
        printf("%s\n", output[i]);
    }
}

int main() {
    char input[MAX_WIDTH];

    printf("Enter a text to convert to ASCII art: ");
    if (fgets(input, MAX_WIDTH, stdin) != NULL) {
        // Remove trailing newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        print_ascii_art(input);
    } else {
        printf("Input error.\n");
    }

    return 0;
}