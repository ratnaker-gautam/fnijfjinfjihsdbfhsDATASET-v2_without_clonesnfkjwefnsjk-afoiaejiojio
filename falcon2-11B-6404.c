//Falcon2-11B DATASET v1.0 Category: Text to ASCII art generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char input[1000];
    printf("Enter some text: ");
    fgets(input, sizeof(input), stdin);

    int i;
    for (i = 0; input[i]!= '\0'; i++) {
        if (input[i] == 'a' || input[i] == 'A') {
            printf(" ");
        } else if (input[i] == 'b' || input[i] == 'B') {
            printf(" ");
        } else if (input[i] == 'c' || input[i] == 'C') {
            printf(" ");
        } else if (input[i] == 'd' || input[i] == 'D') {
            printf(" ");
        } else if (input[i] == 'e' || input[i] == 'E') {
            printf(" ");
        } else if (input[i] == 'f' || input[i] == 'F') {
            printf(" ");
        } else if (input[i] == 'g' || input[i] == 'G') {
            printf(" ");
        } else if (input[i] == 'h' || input[i] == 'H') {
            printf(" ");
        } else if (input[i] == 'i' || input[i] == 'I') {
            printf(" ");
        } else if (input[i] == 'j' || input[i] == 'J') {
            printf(" ");
        } else if (input[i] == 'k' || input[i] == 'K') {
            printf(" ");
        } else if (input[i] == 'l' || input[i] == 'L') {
            printf(" ");
        } else if (input[i] =='m' || input[i] == 'M') {
            printf(" ");
        } else if (input[i] == 'n' || input[i] == 'N') {
            printf(" ");
        } else if (input[i] == 'o' || input[i] == 'O') {
            printf(" ");
        } else if (input[i] == 'p' || input[i] == 'P') {
            printf(" ");
        } else if (input[i] == 'q' || input[i] == 'Q') {
            printf(" ");
        } else if (input[i] == 'r' || input[i] == 'R') {
            printf(" ");
        } else if (input[i] =='s' || input[i] == 'S') {
            printf(" ");
        } else if (input[i] == 't' || input[i] == 'T') {
            printf(" ");
        } else if (input[i] == 'u' || input[i] == 'U') {
            printf(" ");
        } else if (input[i] == 'v' || input[i] == 'V') {
            printf(" ");
        } else if (input[i] == 'w' || input[i] == 'W') {
            printf(" ");
        } else if (input[i] == 'x' || input[i] == 'X') {
            printf(" ");
        } else if (input[i] == 'y' || input[i] == 'Y') {
            printf(" ");
        } else if (input[i] == 'z' || input[i] == 'Z') {
            printf(" ");
        } else {
            printf("%c", input[i]);
        }
    }
    printf("\n");
    return 0;
}