//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: calm
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>
#include<time.h>

#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char filename[MAX_FILE_NAME];
    char file_extension[10];
    char file_size[20];
    time_t file_timestamp;
} FileInfo;

void get_file_info(FILE* fp, FileInfo* file_info) {
    rewind(fp);
    fseek(fp, 0, SEEK_SET);

    char buffer[MAX_FILE_SIZE];
    memset(buffer, 0, MAX_FILE_SIZE);
    fread(buffer, 1, MAX_FILE_SIZE, fp);

    char* file_extension_start = strrchr(file_info->filename, '.');
    if (file_extension_start == NULL) {
        strcpy(file_info->file_extension, "unknown");
    } else {
        strcpy(file_info->file_extension, file_extension_start + 1);
    }

    file_info->file_size[0] = '\0';
    sprintf(file_info->file_size, "%d bytes", strlen(buffer));

    file_info->file_timestamp = time(NULL);
}

void print_file_info(FileInfo* file_info) {
    printf("Filename: %s\n", file_info->filename);
    printf("File Extension: %s\n", file_info->file_extension);
    printf("File Size: %s\n", file_info->file_size);
    printf("File Timestamp: %s\n", ctime(&file_info->file_timestamp));
}

int main() {
    char input_file[MAX_FILE_NAME];
    printf("Enter the name of the input file: ");
    scanf("%s", input_file);

    FILE* fp = fopen(input_file, "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    FileInfo file_info;
    get_file_info(fp, &file_info);

    fclose(fp);

    printf("File Information:\n");
    print_file_info(&file_info);

    return 0;
}