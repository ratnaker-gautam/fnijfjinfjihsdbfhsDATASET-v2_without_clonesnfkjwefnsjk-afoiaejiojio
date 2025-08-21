//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_ART_WIDTH 80
#define ASCII_ART_HEIGHT 24

typedef struct {
    char *text;
    int font_size;
    int bold;
    int italic;
    int underline;
} AsciiArtText;

void generate_ascii_art(AsciiArtText *texts, int num_texts, FILE *output) {
    int max_text_width = 0;
    for (int i = 0; i < num_texts; i++) {
        int text_width = strlen(texts[i].text) * (texts[i].font_size + 2) + 2;
        if (text_width > max_text_width) {
            max_text_width = text_width;
        }
    }

    for (int y = 0; y < ASCII_ART_HEIGHT; y++) {
        for (int x = 0; x < ASCII_ART_WIDTH; x++) {
            fprintf(output, " ");
        }
        fprintf(output, "\n");
    }

    for (int i = 0; i < num_texts; i++) {
        int x = (ASCII_ART_WIDTH - max_text_width) / 2;
        int y = (ASCII_ART_HEIGHT - texts[i].font_size) / 2;

        if (texts[i].bold) {
            fprintf(output, "\033[1m");
        }
        if (texts[i].italic) {
            fprintf(output, "\033[3m");
        }
        if (texts[i].underline) {
            fprintf(output, "\033[4m");
        }
        fprintf(output, "%s", texts[i].text);
        if (texts[i].bold) {
            fprintf(output, "\033[22m");
        }
        if (texts[i].italic) {
            fprintf(output, "\033[23m");
        }
        if (texts[i].underline) {
            fprintf(output, "\033[24m");
        }
    }
}

int main() {
    AsciiArtText texts[] = {
        {"Hello, World!", 24, 0, 0, 0},
        {"Lorem ipsum dolor sit amet.", 18, 0, 1, 0},
        {"The quick brown fox jumps over the lazy dog.", 16, 1, 0, 1}
    };
    int num_texts = sizeof(texts) / sizeof(texts[0]);

    FILE *output = fopen("ascii_art.txt", "w");
    if (output == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    generate_ascii_art(texts, num_texts, output);

    fclose(output);
    printf("ASCII art generated successfully!\n");

    return 0;
}