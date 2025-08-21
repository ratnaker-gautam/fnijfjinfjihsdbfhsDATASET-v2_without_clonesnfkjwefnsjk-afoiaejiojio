//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80

void print_char(char c) {
    printf("%c", c);
}

void print_line(char *line) {
    int i;
    for (i = 0; i < strlen(line); i++) {
        print_char(line[i]);
    }
    printf("\n");
}

void print_image(char *filename) {
    FILE *fp;
    char line[MAX_WIDTH + 1];
    int i, j;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_WIDTH, fp)!= NULL) {
        int k = 0;
        for (j = 0; j < strlen(line); j++) {
            if (isalnum(line[j])) {
                line[k++] = tolower(line[j]);
            }
        }
        line[k] = '\0';
        print_line(line);
        i++;
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        exit(1);
    }

    print_image(argv[1]);

    return 0;
}