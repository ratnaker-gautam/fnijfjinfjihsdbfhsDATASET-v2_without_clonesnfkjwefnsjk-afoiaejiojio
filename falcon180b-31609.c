//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 80
#define ASCII_ART_FILE "ascii_art.txt"

typedef struct {
    char *text;
    int width;
} TextToAsciiArt;

void generate_ascii_art(char *text, int width) {
    int i, j;
    for (i = 0; i < strlen(text); i++) {
        for (j = 0; j < width; j++) {
            printf("%c", text[i]);
        }
        printf("\n");
    }
}

int main() {
    FILE *fp;
    char line[MAX_WIDTH];
    int max_width = 0;
    TextToAsciiArt ascii_art[100];
    int num_lines = 0;

    fp = fopen(ASCII_ART_FILE, "r");
    if (fp == NULL) {
        printf("Error: Unable to open file %s.\n", ASCII_ART_FILE);
        exit(1);
    }

    while (fgets(line, MAX_WIDTH, fp)!= NULL) {
        int len = strlen(line);
        if (len > max_width) {
            max_width = len;
        }
        ascii_art[num_lines].text = line;
        ascii_art[num_lines].width = len;
        num_lines++;
    }

    fclose(fp);

    for (int i = 0; i < num_lines; i++) {
        generate_ascii_art(ascii_art[i].text, max_width);
        printf("\n");
    }

    return 0;
}