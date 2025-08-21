//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[{]}\\|;:'\",<.>/?`~"

void print_art(char *text) {
    int len = strlen(text);
    int rows = (len + WIDTH - 1) / WIDTH;
    int cols;

    for (int i = 0; i < rows; i++) {
        cols = WIDTH;
        if (i == rows - 1 && len % WIDTH!= 0) {
            cols = len % WIDTH;
        }

        for (int j = 0; j < cols; j++) {
            printf("%c", text[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int main() {
    char input[1000];
    printf("Enter some text: ");
    fgets(input, sizeof(input), stdin);

    char *text = strtok(input, " ");
    while (text!= NULL) {
        int len = strlen(text);
        int rows = (len + WIDTH - 1) / WIDTH;
        int cols;

        for (int i = 0; i < rows; i++) {
            cols = WIDTH;
            if (i == rows - 1 && len % WIDTH!= 0) {
                cols = len % WIDTH;
            }

            for (int j = 0; j < cols; j++) {
                int index = (int) (rand() % strlen(CHAR_SET));
                printf("%c", CHAR_SET[index]);
            }
            printf("\n");
        }

        text = strtok(NULL, " ");
    }

    return 0;
}