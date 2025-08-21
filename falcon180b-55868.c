//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: grateful
// C Text to ASCII art generator

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 1000
#define ASCII_ART_WIDTH 80

void generate_ascii_art(char* text) {
    int length = strlen(text);
    int center_index = (ASCII_ART_WIDTH - length) / 2;
    int i, j;

    for (i = 0; i < ASCII_ART_WIDTH; i++) {
        printf("-");
    }
    printf("\n");

    for (i = 0; i < center_index; i++) {
        printf(" ");
    }
    printf("%s\n", text);

    for (i = 0; i < center_index; i++) {
        printf(" ");
    }
    for (i = 0; i < length; i++) {
        printf("%c", text[i]);
    }
    printf("\n");

    for (i = 0; i < ASCII_ART_WIDTH; i++) {
        printf("-");
    }
    printf("\n");
}

int main() {
    char input_text[MAX_TEXT_LENGTH];

    printf("Enter a text to convert into ASCII art:\n");
    fgets(input_text, MAX_TEXT_LENGTH, stdin);
    input_text[strcspn(input_text, "\n")] = '\0';

    generate_ascii_art(input_text);

    return 0;
}

/* Sample Output:

Enter a text to convert into ASCII art:
Hello, World!
--------------------------------------------------
Hello, World!
--------------------------------------------------
*/