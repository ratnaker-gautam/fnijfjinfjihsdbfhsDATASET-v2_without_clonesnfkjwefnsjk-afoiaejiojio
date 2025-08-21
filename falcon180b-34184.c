//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 1024
#define MAX_FILE_CONTENT_LENGTH 1000000

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
} File;

void encrypt_file(File *file) {
    int i, j;
    for (i = 0; i < strlen(file->content); i++) {
        if (file->content[i] >= 'a' && file->content[i] <= 'z') {
            file->content[i] = file->content[i] + 13;
        } else if (file->content[i] >= 'A' && file->content[i] <= 'Z') {
            file->content[i] = file->content[i] - 13;
        }
    }
}

int main() {
    File input_file;
    char input_filename[MAX_FILE_NAME_LENGTH];
    char input_content[MAX_FILE_CONTENT_LENGTH];
    char output_filename[MAX_FILE_NAME_LENGTH];
    char output_content[MAX_FILE_CONTENT_LENGTH];
    FILE *input_file_ptr, *output_file_ptr;

    printf("Enter input file name: ");
    scanf("%s", input_filename);

    input_file_ptr = fopen(input_filename, "r");
    if (input_file_ptr == NULL) {
        printf("Error: Input file not found!\n");
        return 1;
    }

    fseek(input_file_ptr, 0, SEEK_END);
    int input_file_size = ftell(input_file_ptr);
    fseek(input_file_ptr, 0, SEEK_SET);

    fread(input_content, input_file_size, 1, input_file_ptr);
    fclose(input_file_ptr);

    strcpy(input_file.filename, input_filename);
    strcpy(input_file.content, input_content);

    encrypt_file(&input_file);

    strcpy(output_filename, "encrypted_");
    strcat(output_filename, input_file.filename);

    output_file_ptr = fopen(output_filename, "w");
    if (output_file_ptr == NULL) {
        printf("Error: Output file could not be created!\n");
        return 1;
    }

    fwrite(input_file.content, strlen(input_file.content), 1, output_file_ptr);
    fclose(output_file_ptr);

    printf("File encrypted successfully!\n");
    return 0;
}