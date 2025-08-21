//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_CHARACTERS 5000
#define MAX_MESSAGE_LENGTH 1000
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

char image[WIDTH * HEIGHT];
char hidden_message[MAX_MESSAGE_LENGTH];
int message_length;
int num_hidden_characters;

void generate_random_image() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand() % 26 + 'a';
    }
}

void hide_message() {
    int index = 0;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (isalpha(image[i])) {
            hidden_message[index++] = tolower(image[i]);
        }
    }
    hidden_message[index] = '\0';
    message_length = strlen(hidden_message);
    num_hidden_characters = 0;
}

void show_image() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (isalpha(image[i])) {
            printf("%c", image[i]);
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void show_hidden_message() {
    printf("%sHidden Message:%s %s\n", GREEN, RESET, hidden_message);
    printf("%sLength:%s %d characters\n", YELLOW, RESET, message_length);
    printf("%sNumber of hidden characters:%s %d\n", YELLOW, RESET, num_hidden_characters);
}

int main() {
    srand(time(NULL));
    generate_random_image();
    hide_message();
    show_image();
    show_hidden_message();
    return 0;
}