//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char* name;
    char* color;
    int width;
    int height;
    int x;
    int y;
    int offset;
} Pixel;

int main() {
    Pixel pixels[4];
    pixels[0].name = "Red";
    pixels[0].color = "FF0000";
    pixels[0].width = 5;
    pixels[0].height = 5;
    pixels[0].x = 0;
    pixels[0].y = 0;
    pixels[0].offset = 0;

    pixels[1].name = "Blue";
    pixels[1].color = "0000FF";
    pixels[1].width = 5;
    pixels[1].height = 5;
    pixels[1].x = 10;
    pixels[1].y = 0;
    pixels[1].offset = 10;

    pixels[2].name = "Green";
    pixels[2].color = "00FF00";
    pixels[2].width = 5;
    pixels[2].height = 5;
    pixels[2].x = 20;
    pixels[2].y = 0;
    pixels[2].offset = 20;

    pixels[3].name = "White";
    pixels[3].color = "FFFFFF";
    pixels[3].width = 5;
    pixels[3].height = 5;
    pixels[3].x = 30;
    pixels[3].y = 0;
    pixels[3].offset = 30;

    for (int i = 0; i < 4; i++) {
        printf("Pixel %s (%dx%d): %s\n", pixels[i].name, pixels[i].width, pixels[i].height, pixels[i].color);
    }

    return 0;
}