//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_CHAR 255
#define MIN_HEIGHT 3
#define MAX_HEIGHT 10

typedef struct {
    char ch;
    int height;
} ASCII_CHAR;

void ascii_art_print(ASCII_CHAR ascii[], int len) {
    int i, j;

    for (i = 0; i < len; i++) {
        for (j = 0; j < ascii[i].height; j++) {
            printf(ascii[i].ch > ' ' ? "%c" : "%s", ascii[i].ch > ' ' ? ascii[i].ch : " ");
        }
        printf("\n");
    }
}

int main() {
    char input[100];
    int len, i, j;
    ASCII_CHAR ascii_arr[MAX_CHAR];

    printf("Enter text: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    len = 0;

    for (i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            if (len >= MAX_CHAR) {
                printf("Error: Maximum character limit reached.\n");
                return -1;
            }
            ascii_arr[len++] = (ASCII_CHAR){input[i], rand() % (MAX_HEIGHT - MIN_HEIGHT + 1) + MIN_HEIGHT};
        }
    }

    ascii_art_print(ascii_arr, len);

    return 0;
}