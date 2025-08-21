//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

int main(void) {
    char text[100];
    int i, j, k;

    printf("Enter text: ");
    scanf("%s", text);

    for (i = 0; i < strlen(text); i++) {
        for (j = 0; j < 7; j++) {
            for (k = 0; k < 5; k++) {
                if (text[i] == 'A' && (j == 0 || j == 6 || k == 2)) {
                    printf("*");
                } else if (text[i] == 'B' && (j == 0 || j == 2 || j == 6 || k == 3 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'C' && (j == 0 || j == 6 || k == 1 || k == 2 || k == 3)) {
                    printf("*");
                } else if (text[i] == 'D' && (j == 0 || j == 2 || j == 6 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'E' && (j == 0 || j == 6 || k == 1 || k == 3 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'F' && (j == 0 || j == 6 || k == 1 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'G' && (j == 0 || j == 6 || k == 1 || k == 2 || k == 3 || k == 5)) {
                    printf("*");
                } else if (text[i] == 'H' && (j == 2 || j == 6 || k == 1 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'I' && (j == 0 || j == 6 || k == 3)) {
                    printf("*");
                } else if (text[i] == 'J' && (j == 0 || j == 6 || k == 3 || k == 4 || k == 5)) {
                    printf("*");
                } else if (text[i] == 'K' && (j == 2 || j == 6 || k == 1 || k == 4 || k == 5)) {
                    printf("*");
                } else if (text[i] == 'L' && (j == 0 || j == 6 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'M' && (j == 2 || j == 6 || k == 1 || k == 3)) {
                    printf("*");
                } else if (text[i] == 'N' && (j == 2 || j == 6 || k == 1 || k == 2 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'O' && (j == 0 || j == 6 || k == 1 || k == 2 || k == 3 || k == 4 || k == 5)) {
                    printf("*");
                } else if (text[i] == 'P' && (j == 0 || j == 2 || j == 6 || k == 1 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'Q' && (j == 0 || j == 6 || k == 1 || k == 2 || k == 3 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'R' && (j == 0 || j == 2 || j == 6 || k == 1 || k == 4 || k == 5)) {
                    printf("*");
                } else if (text[i] == 'S' && (j == 0 || j == 2 || j == 6 || k == 1 || k == 3 || k == 5)) {
                    printf("*");
                } else if (text[i] == 'T' && (j == 0 || j == 6 || k == 3)) {
                    printf("*");
                } else if (text[i] == 'U' && (j == 2 || j == 6 || k == 1 || k == 2 || k == 3 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'V' && (j == 2 || j == 6 || k == 1 || k == 3)) {
                    printf("*");
                } else if (text[i] == 'W' && (j == 2 || j == 6 || k == 1 || k == 2 || k == 3 || k == 4)) {
                    printf("*");
                } else if (text[i] == 'X' && (j == 2 || j == 6 || k == 1 || k == 3 || k == 5)) {
                    printf("*");
                } else if (text[i] == 'Y' && (j == 2 || j == 6 || k == 1 || k == 3)) {
                    printf("*");
                } else if (text[i] == 'Z' && (j == 0 || j == 6 || k == 1 || k == 2 || k == 5)) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}