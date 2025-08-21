//MISTRAL-7B DATASET v1.0 Category: Digital Watermarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_CHAR 255
#define MAX_LINE 512
#define WATERMARK "DigitalWatermarkingByMe"

typedef struct {
    char text[MAX_LINE];
    int len;
} line_t;

void watermark(char *str) {
    int i, j, watermark_len = strlen(WATERMARK);

    for (i = 0; str[i + watermark_len] != '\0'; i++) {
        for (j = i; j < i + watermark_len; j++) {
            str[j] += 10;
        }
        str[i + watermark_len] = '_';
    }
}

int main() {
    FILE *fp;
    line_t lines[100];
    char buffer[MAX_LINE];
    int i, len, num_lines = 0;

    srand(time(NULL));

    fp = fopen("test.txt", "w");

    while (fgets(buffer, MAX_LINE, stdin) != NULL) {
        len = strlen(buffer);
        if (len > MAX_LINE - 1) {
            printf("Line too long, truncated\n");
            continue;
        }

        strcpy(lines[num_lines].text, buffer);
        lines[num_lines].len = len;
        num_lines++;
    }

    for (i = 0; i < num_lines; i++) {
        watermark(lines[i].text);
        fprintf(fp, "%s\n", lines[i].text);
    }

    fclose(fp);

    for (i = 0; i < num_lines; i++) {
        printf("%s\n", lines[i].text);
    }

    return 0;
}