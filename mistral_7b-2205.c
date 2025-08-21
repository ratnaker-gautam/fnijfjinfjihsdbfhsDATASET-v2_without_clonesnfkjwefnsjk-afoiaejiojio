//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define ART_WIDTH 50
#define ART_HEIGHT 10

void print_ascii_art(char *message, int width, int height) {
    int i, j, len;
    char art[height][width];

    len = strlen(message);

    // Fill the art array with a pattern
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            art[i][j] = '*';
        }
    }

    // Print the first and last character of each word
    for (i = 0; i < len; i++) {
        for (j = 0; j < strlen(message + i) && (i + j) < len; j++) {
            if (isalpha(message[i + j])) {
                art[j / 2][i] = toupper(message[i + j]);
                art[j / 2 + height / 2][i] = toupper(message[i + j]);
            }
        }
    }

    // Print the art
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%c", art[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char message[100];
    int width, height;

    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0';

    width = ART_WIDTH;
    height = ART_HEIGHT;

    if (strlen(message) > width * height / 2) {
        printf("Error: Message is too long.\n");
        return 1;
    }

    print_ascii_art(message, width, height);

    return 0;
}