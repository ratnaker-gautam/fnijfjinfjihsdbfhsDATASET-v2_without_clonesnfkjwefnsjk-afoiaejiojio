//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 40
#define HEIGHT 10

void print_border(void) {
    printf("\033[1;1H"); // Go to home position
    for (int i = 0; i < WIDTH * 2 + 4; i++)
        printf(i % 2 == 0 ? "║" : "═");
    printf("\n");
}

void print_text(const char *text) {
    int length = strlen(text);
    int scroll_height = (length + WIDTH - 1) / WIDTH;

    if (scroll_height > HEIGHT) {
        printf("Text too long for the scroll!\n");
        return;
    }

    print_border();

    for (int i = 0; i < scroll_height; i++) {
        for (int j = 0; j < WIDTH && i * WIDTH + j < length; j++) {
            char c = text[i * WIDTH + j];
            if (isalpha(c) || isspace(c) || c == '\'' || c == ':' || c == ',' || c == '.' || c == '!' || c == '?' || c == ';' || c == ':' || c == '(' || c == ')' || c == '-') {
                printf("%c", (isalpha(c) || isspace(c) || c == '\'') ? c : (c == ',' ? ',' : '.'));
            } else {
                printf(" _");
            }
        }
        printf(" |");
        for (int j = 0; j < WIDTH && i * WIDTH + j < length; j++) {
            if (i * WIDTH + j < length - 1)
                printf(" __");
            else
                printf(" __\n");
        }
    }

    print_border();
}

int main() {
    char input[100];

    printf("Enter your text (max 100 characters): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    print_text(input);

    return 0;
}