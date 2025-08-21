//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_LINE_LENGTH 1024

void printAsciiArt(char input[]) {
    char asciiArt[95][6] = {
        {"   "}, // Space
        {"  *"}, // ! 
        {" @ "}, // " 
        {"   "}, // #
        {" @ "}, // $
        {"   "}, // %
        {"   "}, // ^
        {"   "}, // &
        {"   "}, // '
        {"   "}, // (
        {"   "}, // )
        {"   "}, // *
        {"   "}, // +
        {"   "}, // ,
        {"   "}, // -
        {"   "}, // .
        {"   "}, // /
        {"  A"}, // A
        {"  B"}, // B
        {"  C"}, // C
        {"  D"}, // D
        {"  E"}, // E
        {"  F"}, // F
        {"  G"}, // G
        {"  H"}, // H
        {"  I"}, // I
        {"  J"}, // J
        {"  K"}, // K
        {"  L"}, // L
        {"  M"}, // M
        {"  N"}, // N
        {"  O"}, // O
        {"  P"}, // P
        {"  Q"}, // Q
        {"  R"}, // R
        {"  S"}, // S
        {"  T"}, // T
        {"  U"}, // U
        {"  V"}, // V
        {"  W"}, // W
        {"  X"}, // X
        {"  Y"}, // Y
        {"  Z"}, // Z
        {"   "}, // [
        {"   "}, // \
        {"   "}, // ]
        {"   "}, // ^
        {"   "}, // _
        {"   "}, // `
        {" a "}, // a
        {" b "}, // b
        {" c "}, // c
        {" d "}, // d
        {" e "}, // e
        {" f "}, // f
        {" g "}, // g
        {" h "}, // h
        {" i "}, // i
        {" j "}, // j
        {" k "}, // k
        {" l "}, // l
        {" m "}, // m
        {" n "}, // n
        {" o "}, // o
        {" p "}, // p
        {" q "}, // q
        {" r "}, // r
        {" s "}, // s
        {" t "}, // t
        {" u "}, // u
        {" v "}, // v
        {" w "}, // w
        {" x "}, // x
        {" y "}, // y
        {" z "}, // z
        {"   "}, // {
        {"   "}, // |
        {"   "}, // }
        {" ~ "}, // ~
    };

    int i;
    for (i = 0; i < strlen(input); i++) {
        char ch = input[i];

        if (ch >= 32 && ch <= 126) {
            printf("%s", asciiArt[ch - 32]);
        } else {
            printf("   "); // Just a space for unrecognized characters
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the ASCII Art Generator!\n");
    printf("Type your message and watch it transform:\n");
    
    while (1) {
        printf("Please enter a message ('exit' to quit): ");
        if (!fgets(input, MAX_INPUT, stdin)) {
            perror("Input error");
            return 1;
        }
        
        // Remove newline character if present
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Thanks for using the ASCII Art Generator. 🎨\n");
            break;
        }

        printf("Here is your ASCII Art:\n");
        printAsciiArt(input);
    }

    return 0;
}