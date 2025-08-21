//Falcon2-11B DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void morse_code(char c) {
    if (c == '.' || c == '-')
        printf("-.-.-");
    else if (c == 'A' || c == 'B' || c == 'C' || c == 'D' || c == 'E' || c == 'F' || c == 'G' || c == 'H' || c == 'I' || c == 'J' || c == 'K' || c == 'L' || c == 'M' || c == 'N' || c == 'O' || c == 'P' || c == 'Q' || c == 'R' || c == 'S' || c == 'T' || c == 'U' || c == 'V' || c == 'W' || c == 'X' || c == 'Y' || c == 'Z' || c == 'a' || c == 'b' || c == 'c' || c == 'd' || c == 'e' || c == 'f' || c == 'g' || c == 'h' || c == 'i' || c == 'j' || c == 'k' || c == 'l' || c =='m' || c == 'n' || c == 'o' || c == 'p' || c == 'q' || c == 'r' || c =='s' || c == 't' || c == 'u' || c == 'v' || c == 'w' || c == 'x' || c == 'y' || c == 'z') {
        printf("-");
    } else if (c == '(' || c == ')') {
        printf("--");
    } else if (c == '[' || c == ']') {
        printf("---");
    } else if (c == '!' || c == '?') {
        printf("..-.-");
    } else if (c == '\'') {
        printf(".----");
    } else if (c == ',') {
        printf("--..");
    } else if (c == '.' || c == '-') {
        printf("-.-");
    } else if (c == '/') {
        printf("..--");
    } else if (c == '0') {
        printf(".----");
    } else if (c == '1') {
        printf("..---");
    } else if (c == '2') {
        printf("...--");
    } else if (c == '3') {
        printf("....-");
    } else if (c == '4') {
        printf(".....");
    } else if (c == '5') {
        printf(".....-");
    } else if (c == '6') {
        printf("-....");
    } else if (c == '7') {
        printf("--...");
    } else if (c == '8') {
        printf("---..");
    } else if (c == '9') {
        printf(".----");
    } else if (c == ':' || c == ';') {
        printf("--.-");
    } else if (c == '"' || c == '<' || c == '>') {
        printf("..");
    } else if (c == '*') {
        printf(".....");
    } else if (c == '~') {
        printf(".----");
    } else {
        printf("Error: Invalid character!");
    }
}

int main() {
    char input[100];
    printf("Enter text to convert to Morse code: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character

    for (int i = 0; i < strlen(input); i++) {
        morse_code(input[i]);
        printf("\n");
    }

    return 0;
}