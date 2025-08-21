//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: satisfied
#include <stdio.h>

// Define the width and height of the pixel art
#define WIDTH 80
#define HEIGHT 50

// Define the character set for the pixel art
#define CHAR_SPACE''
#define CHAR_SEMICOLON ';'
#define CHAR_EXCLAMATION '!'
#define CHAR_COMMA ','
#define CHAR_QUESTION '?'
#define CHAR_COLON ':'
#define CHAR_AT '@'
#define CHAR_A 'A'
#define CHAR_B 'B'
#define CHAR_C 'C'
#define CHAR_D 'D'
#define CHAR_E 'E'
#define CHAR_F 'F'
#define CHAR_G 'G'
#define CHAR_H 'H'
#define CHAR_I 'I'
#define CHAR_J 'J'
#define CHAR_K 'K'
#define CHAR_L 'L'
#define CHAR_M 'M'
#define CHAR_N 'N'
#define CHAR_O 'O'
#define CHAR_P 'P'
#define CHAR_Q 'Q'
#define CHAR_R 'R'
#define CHAR_S 'S'
#define CHAR_T 'T'
#define CHAR_U 'U'
#define CHAR_V 'V'
#define CHAR_W 'W'
#define CHAR_X 'X'
#define CHAR_Y 'Y'
#define CHAR_Z 'Z'
#define CHAR_0 '0'
#define CHAR_1 '1'
#define CHAR_2 '2'
#define CHAR_3 '3'
#define CHAR_4 '4'
#define CHAR_5 '5'
#define CHAR_6 '6'
#define CHAR_7 '7'
#define CHAR_8 '8'
#define CHAR_9 '9'

// Function to draw a single pixel
void drawPixel(int x, int y) {
    printf("%c", (char)(y % 16 + 'A'));
}

// Function to draw the pixel art
void drawPixelArt() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            drawPixel(x, y);
        }
    }
}

int main() {
    drawPixelArt();
    return 0;
}