//Falcon2-11B DATASET v1.0 Category: Ebook reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void read_file(FILE *fp);
void display_lines(FILE *fp);
void navigate(FILE *fp, char direction);

int main() {
    FILE *fp;
    char filename[100];

    printf("Enter the name of the file to read: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(fp);
    fclose(fp);

    return 0;
}

void read_file(FILE *fp) {
    char line[100];
    int line_count = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        line_count++;
        printf("%s\n", line);
    }

    printf("Total lines: %d\n", line_count);
}

void display_lines(FILE *fp) {
    char line[100];
    int line_count = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        line_count++;
        printf("%s\n", line);
    }

    printf("Total lines: %d\n", line_count);
}

void navigate(FILE *fp, char direction) {
    char line[100];
    int line_count = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        line_count++;
        printf("%s\n", line);
    }

    printf("Total lines: %d\n", line_count);
}