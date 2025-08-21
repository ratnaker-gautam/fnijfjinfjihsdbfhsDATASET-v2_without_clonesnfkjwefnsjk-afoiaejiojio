//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

#define WIDTH 40
#define LINE_COUNT 10

char pattern[LINE_COUNT][WIDTH];

void print_border() {
    int i;
    printf("\033[1;1H"); // Move cursor to home position
    for (i = 0; i < WIDTH; i++) {
        printf("%c", 201);
    }
    printf("\n");
    for (i = 0; i < WIDTH; i++) {
        printf("%c", 205);
    }
    printf("\n");
}

void print_title(char title[]) {
    int i, len = strlen(title);
    printf("%s", title);
    for (i = len; i < WIDTH; i++) {
        printf(" ");
    }
    printf("\n");
}

void print_pattern() {
    int i, j;
    for (i = 0; i < LINE_COUNT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (j < WIDTH / 2 || j > WIDTH * 3 / 4) {
                pattern[i][j] = ' ';
            } else {
                if (i == 0 || i == LINE_COUNT - 1) {
                    pattern[i][j] = '*';
                } else {
                    pattern[i][j] = ' ';
                }
            }
        }
        pattern[i][WIDTH - 1] = '\0';
    }
}

void print_lines() {
    int i;
    for (i = 0; i < LINE_COUNT; i++) {
        printf("%s\n", pattern[i]);
    }
}

int main() {
    int i;
    print_border();
    print_title("A Study in Patterns");
    print_pattern();
    print_lines();
    for (i = 0; i < 3; i++) {
        printf("\033[%dA", i * LINE_COUNT + 1); // Move cursor up
        printf("Press enter to continue...");
        getchar();
        printf("\033[%dA", i * LINE_COUNT); // Move cursor back
    }
    print_title("The End");
    print_border();
    return 0;
}