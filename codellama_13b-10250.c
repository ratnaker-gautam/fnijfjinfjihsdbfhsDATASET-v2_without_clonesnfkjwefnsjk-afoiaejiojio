//Code Llama-13B DATASET v1.0 Category: Text to ASCII art generator ; Style: mathematical
// Text to ASCII art generator example program
#include <stdio.h>
#include <string.h>

void print_ascii_art(char* text) {
    int i, j, k, l;
    int len = strlen(text);
    for (i = 0; i < len; i++) {
        printf("%c ", text[i]);
        if (text[i] == ' ') {
            printf("\n");
            continue;
        }
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 5; k++) {
                if (j == 0 || j == 4) {
                    printf(" ");
                } else if (k == 0 || k == 4) {
                    printf(" ");
                } else {
                    printf("-");
                }
            }
            printf("\n");
        }
        for (l = 0; l < 5; l++) {
            for (k = 0; k < 5; k++) {
                if (l == 0 || l == 4) {
                    printf(" ");
                } else if (k == 0 || k == 4) {
                    printf(" ");
                } else {
                    printf("|");
                }
            }
            printf("\n");
        }
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 5; k++) {
                if (j == 0 || j == 4) {
                    printf(" ");
                } else if (k == 0 || k == 4) {
                    printf(" ");
                } else {
                    printf("-");
                }
            }
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    char text[] = "Hello, World!";
    print_ascii_art(text);
    return 0;
}