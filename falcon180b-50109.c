//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char backup_file_name[MAX_FILE_NAME_LENGTH];
    time_t last_modified_time;
} file_backup_t;

void backup_file(const char* file_name, const char* backup_file_name) {
    FILE* input_file = fopen(file_name, "rb");
    if (input_file == NULL) {
        printf("Error: unable to open file '%s'\n", file_name);
        exit(1);
    }

    FILE* output_file = fopen(backup_file_name, "wb");
    if (output_file == NULL) {
        printf("Error: unable to open file '%s'\n", backup_file_name);
        exit(1);
    }

    char buffer[1024];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), input_file)) > 0) {
        fwrite(buffer, 1, bytes_read, output_file);
    }

    fclose(input_file);
    fclose(output_file);
}

int main() {
    int num_files;
    printf("Enter the number of files to backup: ");
    scanf("%d", &num_files);

    file_backup_t* file_backups = (file_backup_t*)malloc(num_files * sizeof(file_backup_t));
    if (file_backups == NULL) {
        printf("Error: unable to allocate memory for file backups\n");
        exit(1);
    }

    for (int i = 0; i < num_files; i++) {
        printf("Enter the file name for file %d: ", i+1);
        scanf("%s", file_backups[i].file_name);

        strcpy(file_backups[i].backup_file_name, file_backups[i].file_name);
        strcat(file_backups[i].backup_file_name, ".bak");

        file_backups[i].last_modified_time = time(NULL);
    }

    printf("Enter the backup interval in seconds: ");
    int backup_interval_seconds;
    scanf("%d", &backup_interval_seconds);

    while (1) {
        time_t current_time = time(NULL);

        for (int i = 0; i < num_files; i++) {
            if (current_time - file_backups[i].last_modified_time >= backup_interval_seconds) {
                backup_file(file_backups[i].file_name, file_backups[i].backup_file_name);
                file_backups[i].last_modified_time = current_time;
            }
        }

        sleep(backup_interval_seconds);
    }

    return 0;
}