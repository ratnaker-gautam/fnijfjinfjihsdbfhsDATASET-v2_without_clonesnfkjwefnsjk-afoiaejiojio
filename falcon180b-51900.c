//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    char content[MAX_LINE_LENGTH];
} file_t;

int compare_files(file_t* file1, file_t* file2) {
    return strcmp(file1->filename, file2->filename);
}

void print_file(file_t* file) {
    printf("Filename: %s\nContent:\n%s\n", file->filename, file->content);
}

void read_files(file_t files[], int num_files) {
    for (int i = 0; i < num_files; i++) {
        printf("Enter filename for file %d: ", i+1);
        scanf("%s", files[i].filename);

        FILE* fp = fopen(files[i].filename, "r");
        if (fp == NULL) {
            printf("Error: File not found.\n");
            exit(1);
        }

        char line[MAX_LINE_LENGTH];
        while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
            strcat(files[i].content, line);
        }

        fclose(fp);
    }
}

void write_files(file_t files[], int num_files) {
    for (int i = 0; i < num_files; i++) {
        FILE* fp = fopen(files[i].filename, "w");
        if (fp == NULL) {
            printf("Error: File not found.\n");
            exit(1);
        }

        fprintf(fp, "%s", files[i].content);

        fclose(fp);
    }
}

int main() {
    int num_files;
    printf("Enter number of files to synchronize: ");
    scanf("%d", &num_files);

    file_t files[num_files];
    read_files(files, num_files);

    qsort(files, num_files, sizeof(file_t), compare_files);

    write_files(files, num_files);

    printf("Files synchronized successfully!\n");

    return 0;
}