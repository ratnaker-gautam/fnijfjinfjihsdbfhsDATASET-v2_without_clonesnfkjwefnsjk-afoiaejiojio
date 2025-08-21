//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define ASCII_WIDTH 5
#define ASCII_HEIGHT 7

const char *alphabet[26][ASCII_HEIGHT] = {
    {"  ##  ", " #  # ", " #  # ", " #### ", " #  # ", " #  # ", " #  # "},  // A
    {" ###  ", " #  # ", " #  # ", " ###  ", " #  # ", " #  # ", " ###  "},  // B
    {"  ### ", " #    ", " #    ", " #    ", " #    ", " #  # ", "  ### "},  // C
    {" ###  ", " #  # ", " #  # ", " #  # ", " #  # ", " #  # ", " ###  "},  // D
    {" #### ", " #    ", " #    ", " ###  ", " #    ", " #    ", " #### "},  // E
    {" #### ", " #    ", " #    ", " ###  ", " #    ", " #    ", " #    "},  // F
    {"  ### ", " #    ", " #    ", " #  ##", " #  # ", " #  # ", "  ##  "},  // G
    {" #  # ", " #  # ", " #  # ", " ###  ", " #  # ", " #  # ", " #  # "},  // H
    {"  ### ", "   #  ", "   #  ", "   #  ", "   #  ", "   #  ", "  ### "},  // I
    {"   ## ", "    # ", "    # ", "    # ", "    # ", " #  # ", "  ##  "},  // J
    {" #  # ", " # #  ", " ##   ", " # #  ", " #  # ", " #  # ", " #  # "},  // K
    {" #    ", " #    ", " #    ", " #    ", " #    ", " #    ", " #### "},  // L
    {" #  # ", " ## ##", " #  # ", " #  # ", " #  # ", " #  # ", " #  # "},  // M
    {" #  # ", " ##  #", " # # #", " #  ##", " #  # ", " #  # ", " #  # "},  // N
    {"  ##  ", " #  # ", " #  # ", " #  # ", " #  # ", " #  # ", "  ##  "},  // O
    {" ###  ", " #  # ", " #  # ", " ###  ", " #    ", " #    ", " #    "},  // P
    {"  ### ", " #  # ", " #  # ", " #  # ", " #  # ", " # #  ", "  ##  "},  // Q
    {" ###  ", " #  # ", " #  # ", " ###  ", " # #  ", " #  # ", " #  # "},  // R
    {"  ### ", " #    ", " #    ", "  ##  ", "    # ", " #  # ", "  ### "},  // S
    {" #####", "   #  ", "   #  ", "   #  ", "   #  ", "   #  ", "   #  "},  // T
    {" #  # ", " #  # ", " #  # ", " #  # ", " #  # ", " ## ##", "  ##  "},  // U
    {" #  # ", " #  # ", " #  # ", "  # # ", "   #  ", "   #  ", "   #  "},  // V
    {" #  # ", " #  # ", " #  # ", " ## ##", " ## ##", " #  # ", " #  # "},  // W
    {" #  # ", " #  # ", "  ##  ", "   #  ", "  ##  ", " #  # ", " #  # "},  // X
    {" #  # ", " #  # ", "  ##  ", "   #  ", "   #  ", "   #  ", "   #  "},  // Y
    {" #####", "    # ", "    # ", "    # ", "    # ", " #  # ", "  ##  "}   // Z
};

void print_ascii(char *input) {
    for (int row = 0; row < ASCII_HEIGHT; row++) {
        for (int i = 0; input[i] != '\0'; i++) {
            if (input[i] >= 'A' && input[i] <= 'Z') {
                printf("%s ", alphabet[input[i] - 'A'][row]);
            } else if (input[i] >= 'a' && input[i] <= 'z') {
                printf("%s ", alphabet[input[i] - 'a'][row]);
            } else {
                printf("      "); // For unsupported characters
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Enter text to convert to ASCII art (A-Z, a-z): ");
    fgets(input, MAX_INPUT, stdin);

    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    print_ascii(input);
    return 0;
}