//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_SIZE 1024
#define MAX_FILE_SIZE (10 * 1024 * 1024) // 10 MB

typedef struct {
    char file_name[MAX_FILE_NAME_SIZE];
    char file_content[MAX_FILE_SIZE];
} file_t;

file_t* create_file(char* file_name) {
    file_t* new_file = malloc(sizeof(file_t));
    strcpy(new_file->file_name, file_name);
    new_file->file_content[0] = '\0';
    return new_file;
}

void delete_file(file_t* file) {
    free(file);
}

void write_to_file(file_t* file, char* content) {
    strcat(file->file_content, content);
}

char* read_from_file(file_t* file) {
    return file->file_content;
}

int main() {
    char input[1024];
    char* token;
    file_t* current_file = NULL;

    while (fgets(input, sizeof(input), stdin)) {
        token = strtok(input, " ");
        if (token == NULL)
            continue;

        if (strcmp(token, "create") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL)
                printf("Error: File name is required for create operation.\n");
            else {
                current_file = create_file(token);
                printf("File '%s' created.\n", token);
            }
        }
        else if (strcmp(token, "delete") == 0) {
            if (current_file == NULL)
                printf("Error: No file selected for delete operation.\n");
            else {
                delete_file(current_file);
                printf("File deleted.\n");
                current_file = NULL;
            }
        }
        else if (strcmp(token, "write") == 0) {
            if (current_file == NULL)
                printf("Error: No file selected for write operation.\n");
            else {
                token = strtok(NULL, " ");
                if (token == NULL)
                    printf("Error: Content is required for write operation.\n");
                else {
                    write_to_file(current_file, token);
                    printf("Content written to file.\n");
                }
            }
        }
        else if (strcmp(token, "read") == 0) {
            if (current_file == NULL)
                printf("Error: No file selected for read operation.\n");
            else {
                char* file_content = read_from_file(current_file);
                printf("File content:\n%s", file_content);
            }
        }
        else
            printf("Invalid operation: %s\n", input);
    }

    return 0;
}