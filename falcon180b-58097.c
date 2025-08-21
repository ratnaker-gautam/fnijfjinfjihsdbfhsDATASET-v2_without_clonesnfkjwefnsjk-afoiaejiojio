//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LENGTH 100

struct File {
    char name[MAX_FILE_NAME_LENGTH];
    time_t creation_time;
    time_t last_modified_time;
    char backup_name[MAX_FILE_NAME_LENGTH];
};

void backup_file(struct File *file, char *backup_folder) {
    char backup_path[MAX_FILE_NAME_LENGTH + strlen(backup_folder) + 1];
    strcpy(backup_path, backup_folder);
    strcat(backup_path, "/");
    strcat(backup_path, file->backup_name);

    FILE *backup_file = fopen(backup_path, "wb");
    if (backup_file!= NULL) {
        FILE *input_file = fopen(file->name, "rb");
        if (input_file!= NULL) {
            char buffer[1024];
            size_t bytes_read;

            while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), input_file)) > 0) {
                fwrite(buffer, sizeof(char), bytes_read, backup_file);
            }

            fclose(input_file);
        } else {
            printf("Error: Could not open input file %s\n", file->name);
        }

        fclose(backup_file);
    } else {
        printf("Error: Could not create backup file %s\n", backup_path);
    }
}

int main() {
    char backup_folder[MAX_FILE_NAME_LENGTH] = "backup";
    time_t current_time = time(NULL);

    struct File file1 = {
       .name = "file1.txt",
       .creation_time = current_time,
       .last_modified_time = current_time,
       .backup_name = "file1_202110202202.txt"
    };

    struct File file2 = {
       .name = "file2.txt",
       .creation_time = current_time,
       .last_modified_time = current_time,
       .backup_name = "file2_202110202202.txt"
    };

    backup_file(&file1, backup_folder);
    backup_file(&file2, backup_folder);

    return 0;
}