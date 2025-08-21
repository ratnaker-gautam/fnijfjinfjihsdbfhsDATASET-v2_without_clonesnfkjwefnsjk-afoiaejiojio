//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_LINES 1000

char text[MAX_LINES][WIDTH + 1];
int num_lines = 0;

void read_text_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    char line[WIDTH + 1];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (num_lines >= MAX_LINES) {
            printf("Error: Text file is too long\n");
            exit(1);
        }
        strcpy(text[num_lines], line);
        num_lines++;
    }

    fclose(file);
}

void generate_ascii_art(int seed) {
    srand(seed);

    for (int i = 0; i < num_lines; i++) {
        int line_width = strlen(text[i]);
        int padding_width = WIDTH - line_width;

        if (padding_width % 2 == 0) {
            padding_width++;
        }

        int j;
        for (j = 0; j < padding_width / 2; j++) {
            printf(" ");
        }

        printf("%s", text[i]);

        for (; j < padding_width; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <text_file> <seed>\n", argv[0]);
        return 1;
    }

    read_text_file(argv[1]);
    generate_ascii_art(atoi(argv[2]));

    return 0;
}