//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define MAX_LINE_LENGTH 1000

typedef struct {
    char* filename;
    FILE* file;
    int num_lines;
} file_t;

void read_file(file_t* file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file->file)!= NULL) {
        printf("%s", line);
        file->num_lines++;
    }
}

void write_file(file_t* file, char* content) {
    fprintf(file->file, "%s", content);
    file->num_lines = strlen(content);
}

int main() {
    file_t file1, file2;
    char* filename1 = "file1.txt";
    char* filename2 = "file2.txt";
    char* content1 = "Hello, world!";
    char* content2 = "Surrealism is a cultural movement that began in the early 1920s, and is best known for its visual artworks and writings.";

    file1.filename = filename1;
    file1.file = fopen(filename1, "w");
    write_file(&file1, content1);
    fclose(file1.file);

    file2.filename = filename2;
    file2.file = fopen(filename2, "w");
    write_file(&file2, content2);
    fclose(file2.file);

    printf("File 1:\n");
    read_file(&file1);
    printf("\nFile 2:\n");
    read_file(&file2);

    return 0;
}