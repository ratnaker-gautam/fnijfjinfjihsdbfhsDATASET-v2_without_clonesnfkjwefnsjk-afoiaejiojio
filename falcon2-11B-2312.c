//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generatePixelArt(int width, int height, char* filename) {
    FILE* outputFile = fopen(filename, "w");

    if (outputFile == NULL) {
        printf("Failed to open output file.\n");
        exit(1);
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int randomColor = rand() % 8;

            if (randomColor == 0) {
                fprintf(outputFile, "   ");
            } else if (randomColor == 1) {
                fprintf(outputFile, "  +");
            } else if (randomColor == 2) {
                fprintf(outputFile, "  \\");
            } else if (randomColor == 3) {
                fprintf(outputFile, " /\\");
            } else if (randomColor == 4) {
                fprintf(outputFile, "  \\");
            } else if (randomColor == 5) {
                fprintf(outputFile, "  |");
            } else if (randomColor == 6) {
                fprintf(outputFile, " /\\");
            } else if (randomColor == 7) {
                fprintf(outputFile, "  \\");
            }
        }

        fprintf(outputFile, "\n");
    }

    fclose(outputFile);
}

int main() {
    srand(time(NULL));

    int width = 20;
    int height = 20;
    char* filename = "pixel_art.txt";

    generatePixelArt(width, height, filename);

    return 0;
}