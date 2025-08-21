//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_WIDTH  5
#define ASCII_HEIGHT 7
#define ASCII_CHARS  128

char ascii_map[ASCII_CHARS][ASCII_HEIGHT + 1] = {
    // ASCII map represented in a space and '*' characters
    // Add characters from space (' ') to '~' ('~') within ASCII_CHARS
    {"     "}, // Space
    {"     "}, // Exclamation mark !
    {"  *  "}, // Quotation mark "
    {" * * "}, // Number sign #
    {"  *  "}, // Dollar sign $
    {"*    "}, // Percent sign %
    {" * * "}, // Ampersand &
    {" *   "}, // Apostrophe '
    {"  *  "}, // Parenthesis (
    {"  *  "}, // Parenthesis )
    {"     "}, // Asterisk *
    {"  *  "}, // Plus +
    {"     "}, // Comma ,
    {"     "}, // Minus -
    {"     "}, // Period .
    {"     "}, // Slash /
    {"*****"}, // Digit 0
    {"*   *"}, // Digit 1
    {"**** "}, // Digit 2
    {"**** "}, // Digit 3
    {"*  * "}, // Digit 4
    {"**** "}, // Digit 5
    {"*****"}, // Digit 6
    {"**** "}, // Digit 7
    {"*****"}, // Digit 8
    {"*****"}, // Digit 9
    {"     "}, // Colon :
    {"     "}, // Semicolon ;
    {"  *  "}, // Less than <
    {"*****"}, // Equal =
    {"  *  "}, // Greater than >
    {" *   "}, // Question mark ?
    {"**** "}, // At sign @
    {"*****"}, // Capital letter A
    {"**** "}, // Capital letter B
    {"*   *"}, // Capital letter C
    {"**** "}, // Capital letter D
    {"*****"}, // Capital letter E
    {"*****"}, // Capital letter F
    {"*****"}, // Capital letter G
    {"**** "}, // Capital letter H
    {" * * "}, // Capital letter I
    {"    *"}, // Capital letter J
    {"*  * "}, // Capital letter K
    {"*    "}, // Capital letter L
    {"*   *"}, // Capital letter M
    {"*   *"}, // Capital letter N
    {"*****"}, // Capital letter O
    {"**** "}, // Capital letter P
    {"*****"}, // Capital letter Q
    {"**** "}, // Capital letter R
    {"**** "}, // Capital letter S
    {"  *  "}, // Capital letter T
    {"*   *"}, // Capital letter U
    {"*   *"}, // Capital letter V
    {"* * *"}, // Capital letter W
    {" * * "}, // Capital letter X
    {"  *  "}, // Capital letter Y
    {"*   *"}, // Capital letter Z
    {"     "}, // Left square bracket [
    {"  *  "}, // Backslash \
    {"     "}, // Right square bracket ]
    {"     "}, // Caret ^
    {"     "}, // Underscore _
    {"     "}, // Grave accent `
    {"*****"}, // Lowercase letter a
    {"**** "}, // Lowercase letter b
    {"     "}, // Lowercase letter c
    {"     "}, // Lowercase letter d
    {"*****"}, // Lowercase letter e
    {"*****"}, // Lowercase letter f
    {"*****"}, // Lowercase letter g
    {"**** "}, // Lowercase letter h
    {"  *  "}, // Lowercase letter i
    {"    *"}, // Lowercase letter j
    {"*  * "}, // Lowercase letter k
    {"*    "}, // Lowercase letter l
    {"*   *"}, // Lowercase letter m
    {"*   *"}, // Lowercase letter n
    {"*****"}, // Lowercase letter o
    {"**** "}, // Lowercase letter p
    {"*****"}, // Lowercase letter q
    {"**** "}, // Lowercase letter r
    {"**** "}, // Lowercase letter s
    {"  *  "}, // Lowercase letter t
    {"*   *"}, // Lowercase letter u
    {"*   *"}, // Lowercase letter v
    {"* * *"}, // Lowercase letter w
    {" * * "}, // Lowercase letter x
    {"  *  "}, // Lowercase letter y
    {"*   *"}, // Lowercase letter z
    {"     "}, // Left brace {
    {"     "}, // Pipe |
    {"     "}, // Right brace }
    {"     "}, // Tilde ~
};

void print_ascii_art(char *text) {
    int length = strlen(text);
    for (int row = 0; row < ASCII_HEIGHT; row++) {
        for (int i = 0; i < length; i++) {
            char ch = text[i];
            if (ch < 0 || ch >= ASCII_CHARS) {
                ch = ' '; // Out of bounds; treat as space
            }
            printf("%s ", ascii_map[ch][row]);
        }
        printf("\n");
    }
}

int main() {
    char input[100];

    printf("Welcome to the C ASCII Art Generator!\n");
    printf("Enter text to convert to ASCII art (max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input, if present
    input[strcspn(input, "\n")] = 0; 

    printf("\nASCII Art Representation:\n");
    print_ascii_art(input);

    return 0;
}