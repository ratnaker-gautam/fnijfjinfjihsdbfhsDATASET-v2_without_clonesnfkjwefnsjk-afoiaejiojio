//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 1024
#define MAX_LINE_LEN 1024

typedef struct file_info {
    char name[MAX_FILE_NAME_LEN];
    char path[MAX_FILE_NAME_LEN];
    int size;
    time_t modified_time;
} file_info_t;

int compare_file_info(const void *a, const void *b) {
    const file_info_t *file_a = (const file_info_t *)a;
    const file_info_t *file_b = (const file_info_t *)b;

    if (file_a->modified_time > file_b->modified_time) {
        return -1;
    } else if (file_a->modified_time < file_b->modified_time) {
        return 1;
    } else {
        return 0;
    }
}

void print_file_info(const file_info_t *file) {
    printf("Name: %s\n", file->name);
    printf("Path: %s\n", file->path);
    printf("Size: %d bytes\n", file->size);
    printf("Modified time: %s\n", ctime(&file->modified_time));
}

int main() {
    char source_dir[MAX_FILE_NAME_LEN];
    char dest_dir[MAX_FILE_NAME_LEN];

    printf("Enter source directory: ");
    scanf("%s", source_dir);

    printf("Enter destination directory: ");
    scanf("%s", dest_dir);

    FILE *source_file = fopen("file_list.txt", "r");

    if (source_file == NULL) {
        printf("Error: Could not open source file.\n");
        exit(EXIT_FAILURE);
    }

    file_info_t *file_list = NULL;
    int num_files = 0;

    while (fscanf(source_file, "%s %s %d %ld\n", file_list[num_files].name, file_list[num_files].path, &file_list[num_files].size, &file_list[num_files].modified_time) == 4) {
        num_files++;
    }

    fclose(source_file);

    qsort(file_list, num_files, sizeof(file_info_t), compare_file_info);

    for (int i = 0; i < num_files; i++) {
        print_file_info(&file_list[i]);
    }

    return 0;
}