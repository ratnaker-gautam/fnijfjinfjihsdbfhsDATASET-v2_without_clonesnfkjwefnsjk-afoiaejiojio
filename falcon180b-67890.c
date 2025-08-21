//Falcon-180B DATASET v1.0 Category: File handling ; Style: optimized
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_LINE_LEN 1000
#define MAX_FILE_NAME_LEN 100
#define MAX_LINE_NUM 10000

typedef struct {
    char line[MAX_LINE_LEN];
    int line_num;
} Line;

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    FILE *fp;
    int num_lines;
    Line lines[MAX_LINE_NUM];
} File;

void add_line(File *file, char *line) {
    if (file->num_lines >= MAX_LINE_NUM) {
        printf("Error: Maximum number of lines exceeded.\n");
        return;
    }
    strcpy(file->lines[file->num_lines].line, line);
    file->lines[file->num_lines].line_num = file->num_lines + 1;
    file->num_lines++;
}

void print_file_lines(File *file) {
    for (int i = 0; i < file->num_lines; i++) {
        printf("%d: %s\n", file->lines[i].line_num, file->lines[i].line);
    }
}

int main() {
    char file_name[MAX_FILE_NAME_LEN];
    printf("Enter file name: ");
    scanf("%s", file_name);

    FILE *fp = fopen(file_name, "r");
    if (fp == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    File file;
    strcpy(file.file_name, file_name);
    file.fp = fp;
    file.num_lines = 0;

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        add_line(&file, line);
    }

    print_file_lines(&file);

    fclose(fp);
    return 0;
}