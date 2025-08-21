//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 80
#define MAX_ART_WIDTH 100
#define MAX_ART_HEIGHT 50

typedef struct {
    char *text;
    int width;
    int height;
} Art;

Art generate_art(char *text) {
    Art art = {
       .text = text,
       .width = strlen(text),
       .height = 1
    };

    int max_width = 0;
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            max_width++;
        }
    }
    art.width = max_width;

    return art;
}

void print_art(Art art) {
    for (int i = 0; i < art.height; i++) {
        for (int j = 0; j < art.width; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_LINE_LENGTH];
    printf("Enter your text: ");
    fgets(input, MAX_LINE_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    Art art = generate_art(input);
    print_art(art);

    return 0;
}