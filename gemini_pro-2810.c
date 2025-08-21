//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 100

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        line_count++;
        if (line_count > MAX_LINES) {
            printf("Error: Too many lines in file\n");
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    char **lines = malloc(sizeof(char *) * line_count);
    if (lines == NULL) {
        perror("Error allocating memory");
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        free(lines);
        return 1;
    }

    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        size_t len = strlen(line);
        if (line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        lines[i] = malloc(sizeof(char) * len);
        if (lines[i] == NULL) {
            perror("Error allocating memory");
            for (int j = 0; j < i; j++) {
                free(lines[j]);
            }
            free(lines);
            fclose(fp);
            return 1;
        }
        strcpy(lines[i], line);
        i++;
    }

    fclose(fp);

    for (i = 0; i < line_count; i++) {
        printf("%s\n", lines[i]);
        free(lines[i]);
    }
    free(lines);

    return 0;
}