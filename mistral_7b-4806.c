//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 40
#define MAX_HEIGHT 10

typedef struct {
    int x, y;
} Point;

char shock[MAX_HEIGHT][MAX_WIDTH];

void init_shock() {
    int i, j;

    for (i = 0; i < MAX_HEIGHT; i++) {
        for (j = 0; j < MAX_WIDTH; j++) {
            shock[i][j] = ' ';
            if (i < 2 || i > MAX_HEIGHT - 2 || j == MAX_WIDTH / 2) {
                shock[i][j] = '*';
            }
        }
    }
}

void print_shock() {
    int i, j;

    for (i = 0; i < MAX_HEIGHT; i++) {
        for (j = 0; j < MAX_WIDTH; j++) {
            putchar(shock[i][j]);
        }
        putchar('\n');
    }
}

void text_to_shock(const char *text) {
    int len = strlen(text);
    int i, j, k;
    Point points[len];

    for (i = 0, j = 0; i < len; i++) {
        if (text[i] == ' ') {
            continue;
        }

        k = i;
        while (text[k] != ' ' && text[k] != '\0') {
            points[j].x = k - (i - 1 >= 0 ? i - 1 : i);
            points[j].y = (isalpha(text[k]) - 'a' + 2) / 2;
            k++;
        }

        j++;
    }

    for (i = 0; i < len; i++) {
        if (text[i] == ' ') {
            continue;
        }

        for (j = i; j < i + len - i; j++) {
            shock[points[j - i].y][points[j - i].x] = text[j];
            shock[points[j - i].y][points[j - i].x] += 32;
        }
    }
}

int main() {
    const char *text = "SORRY I AM A TEXT TO ASCII ART GENERATOR BUT I CAN'T SAY I'M SORRY!";
    int choice;

    init_shock();

    printf("Original text:\n");
    puts(text);

    text_to_shock(text);
    printf("\nShocked style text:\n");
    print_shock();

    printf("\nDo you want to see the original text again? (1 - yes, 0 - no)\n");
    scanf("%d", &choice);

    if (choice == 1) {
        puts(text);
    }

    return 0;
}