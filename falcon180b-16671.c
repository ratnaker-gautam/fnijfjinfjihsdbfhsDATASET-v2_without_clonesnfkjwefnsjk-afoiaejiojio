//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_SIZE 1000

#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define BLUE "\033[1;34m"
#define RESET "\033[0m"

void generate_image(char *image, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        char color = rand() % 3;
        switch (color) {
            case 0:
                image[i] = '.';
                break;
            case 1:
                image[i] = '*';
                break;
            case 2:
                image[i] = 'o';
                break;
        }
    }
}

void print_image(char *image, int size) {
    for (int i = 0; i < size; i++) {
        printf("%c", image[i]);
    }
    printf("\n");
}

void hide_message(char *image, int size, char *message, int message_size) {
    int message_index = 0;
    for (int i = 0; i < size; i++) {
        if (image[i] == '*' && message_index < message_size) {
            image[i] = tolower(message[message_index]);
            message_index++;
        }
    }
}

void reveal_message(char *image, int size, char *message) {
    for (int i = 0; i < size; i++) {
        if (image[i] >= 'a' && image[i] <= 'z') {
            printf("%c", image[i]);
        } else {
            printf("%c", '.');
        }
    }
}

int main() {
    char image[MAX_SIZE];
    generate_image(image, MAX_SIZE);
    printf("Original image:\n");
    print_image(image, MAX_SIZE);

    char message[MAX_SIZE];
    printf("Enter a message to hide: ");
    scanf("%s", message);

    hide_message(image, MAX_SIZE, message, strlen(message));
    printf("Image with hidden message:\n");
    print_image(image, MAX_SIZE);

    reveal_message(image, MAX_SIZE, message);
    printf("\nRevealed message: %s\n", message);

    return 0;
}