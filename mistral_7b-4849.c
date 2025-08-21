//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define FILE_NAME "example.txt"

void write_file(char *str) {
    FILE *fp;
    fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    fputs(str, fp);
    fclose(fp);
}

void read_file() {
    FILE *fp;
    char line[MAX_LINE];
    int count = 0;

    fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    printf("\nContent of the file:\n");
    while (fgets(line, MAX_LINE, fp) != NULL) {
        printf("%s", line);
        count++;
    }
    fclose(fp);
    printf("\nTotal lines in the file: %d\n", count);
}

void main() {
    char str[MAX_LINE];
    int ch;

    printf("Enter a line to write in the file: \n");
    fgets(str, MAX_LINE, stdin);

    write_file(str);

    printf("\nContent of the file after writing:\n");
    read_file();

    printf("\nPress any key to delete the line written in the file.\n");
    scanf("%c", &ch);

    printf("Deleting line...\n");
    remove(FILE_NAME);
    printf("File deleted.\n");

    printf("\nEnter a line to write in the file again:\n");
    fgets(str, MAX_LINE, stdin);

    write_file(str);

    printf("\nContent of the file after writing again:\n");
    read_file();
}