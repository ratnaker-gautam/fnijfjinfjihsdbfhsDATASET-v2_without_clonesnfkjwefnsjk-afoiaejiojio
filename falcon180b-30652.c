//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24
#define CHAR_SET_SIZE 96

typedef struct {
    char ch;
    int freq;
} CharFreq;

CharFreq charFreqs[CHAR_SET_SIZE];

void initCharFreqs() {
    for (int i = 0; i < CHAR_SET_SIZE; i++) {
        charFreqs[i].ch = i;
        charFreqs[i].freq = 0;
    }
}

void updateCharFreqs(char* text) {
    for (int i = 0; i < strlen(text); i++) {
        charFreqs[(int)text[i]].freq++;
    }
}

void printCharFreqs() {
    for (int i = 0; i < CHAR_SET_SIZE; i++) {
        printf("%c %d\n", charFreqs[i].ch, charFreqs[i].freq);
    }
}

void generateAsciiArt(char* text, int width, int height) {
    int maxFreq = 0;
    for (int i = 0; i < CHAR_SET_SIZE; i++) {
        if (charFreqs[i].freq > maxFreq) {
            maxFreq = charFreqs[i].freq;
        }
    }

    int asciiArtWidth = (int)((double)MAX_WIDTH / (double)height * width);
    int asciiArtHeight = height;

    for (int y = 0; y < asciiArtHeight; y++) {
        for (int x = 0; x < asciiArtWidth; x++) {
            int index = 0;
            for (int i = 0; i < CHAR_SET_SIZE; i++) {
                if (charFreqs[i].freq == maxFreq) {
                    index = i;
                    break;
                }
            }
            printf("%c", index);
        }
        printf("\n");
    }
}

int main() {
    char* text = "Hello, World!";
    initCharFreqs();
    updateCharFreqs(text);
    printCharFreqs();
    generateAsciiArt(text, 8, 3);
    return 0;
}