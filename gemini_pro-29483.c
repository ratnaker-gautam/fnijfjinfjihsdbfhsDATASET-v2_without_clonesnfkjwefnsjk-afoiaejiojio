//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

void load_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

     fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

char *ascii_art[] = {
    " ",  ".",  ",",  ":",  ";",  "=",  "!",  "*",  "#",  "$",  "%",  "^",  "&",  "-",  "_",  "+",
    "0",  "1",  "2",  "3",  "4",  "5",  "6",  "7",  "8",  "9",  "A",  "B",  "C",  "D",  "E",  "F",
    "G",  "H",  "I",  "J",  "K",  "L",  "M",  "N",  "O",  "P",  "Q",  "R",  "S",  "T",  "U",  "V",
    "W",  "X",  "Y",  "Z",  "a",  "b",  "c",  "d",  "e",  "f",  "g",  "h",  "i",  "j",  "k",  "l",
    "m",  "n",  "o",  "p",  "q",  "r",  "s",  "t",  "u",  "v",  "w",  "x",  "y",  "z",  "[",  "]",
    "{",  "}",  "|",  "\\", "/",  "?",  "`",  "~",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",
    " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",
    " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " ",  " "
};

void ascii_art_converter() {
    int x, y;
    float gray;
    int index;
    char c;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            gray = 0.2126 * image[x][y].r + 0.7152 * image[x][y].g + 0.0722 * image[x][y].b;
            index = round(gray / 255.0 * 63);
            c = ascii_art[index];
            printf("%c", c);
        }
        printf("\n");
    }
}


void display_image() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%3d", image[x][y].r);
        }
        printf("\n");
    }
}


int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    char *filename = argv[1];
    load_image(filename);
  
    printf("Original Image:\n");
    display_image();
    printf("\nASCII Art:\n");
    ascii_art_converter();

    return 0;
}