//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define HEART_SIZE 25
#define KEY_SIZE 16

typedef struct {
    char data[HEART_SIZE * HEART_SIZE];
    int width, height;
} Heart;

void initHeart(Heart *heart, int width, int height) {
    heart->width = width;
    heart->height = height;
    for (int i = 0; i < HEART_SIZE * HEART_SIZE; ++i) {
        heart->data[i] = '.';
    }
}

void drawHeart(Heart *heart) {
    for (int y = 0; y < heart->height; ++y) {
        for (int x = 0; x < heart->width; ++x) {
            int index = y * heart->width + x;
            if (index >= 0 && index < HEART_SIZE * HEART_SIZE) {
                printf("%c", heart->data[index]);
            }
        }
        printf("\n");
    }
}

void setPixel(Heart *heart, int x, int y) {
    int index = y * heart->width + x;
    if (index >= 0 && index < HEART_SIZE * HEART_SIZE) {
        heart->data[index] = '*';
    }
}

int main() {
    srand(time(NULL));

    Heart heart;
    initHeart(&heart, HEART_SIZE, HEART_SIZE);

    int key[KEY_SIZE];
    for (int i = 0; i < KEY_SIZE; ++i) {
        key[i] = rand() % 26 + 'a';
    }

    char message[100];
    printf("Enter your love message: ");
    scanf("%s", message);

    int messageLength = strlen(message);
    for (int i = 0; i < messageLength; ++i) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            c = (c - 'a' + key[i % KEY_SIZE]) % 26 + 'a';
        }
        setPixel(&heart, i % HEART_SIZE, i / HEART_SIZE);
    }

    drawHeart(&heart);

    return 0;
}