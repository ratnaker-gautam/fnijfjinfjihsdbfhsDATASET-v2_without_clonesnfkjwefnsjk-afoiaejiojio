//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024*1024*10) // 10 MB

typedef struct {
    char filename[100];
    int size;
    char data[MAX_FILE_SIZE];
} file_t;

int main() {
    file_t file;
    int i, j;
    char ch;

    // Initialize the file structure
    strcpy(file.filename, "romeo.txt");
    file.size = 0;

    // Read the file
    FILE *fp = fopen(file.filename, "r");
    if (fp == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    // Count the number of lines in the file
    while ((ch = fgetc(fp))!= EOF) {
        if (ch == '\n') {
            file.size++;
        }
    }

    // Read the file again and store it in memory
    rewind(fp);
    file.size = 0;
    while ((ch = fgetc(fp))!= EOF) {
        if (file.size >= MAX_FILE_SIZE) {
            printf("Error: File is too large.\n");
            exit(1);
        }
        file.data[file.size++] = ch;
    }
    fclose(fp);

    // Recover the file
    printf("Recovering file...\n");
    fp = fopen("juliet.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not create output file.\n");
        exit(1);
    }
    for (i = 0; i < file.size; i++) {
        if (file.data[i] == '\n') {
            for (j = i - 1; j >= 0 && file.data[j]!= '\r'; j--) {
                fprintf(fp, "%c", file.data[j]);
            }
            fprintf(fp, "\r\n");
        } else {
            fprintf(fp, "%c", file.data[i]);
        }
    }
    fclose(fp);

    printf("File recovered successfully.\n");

    return 0;
}