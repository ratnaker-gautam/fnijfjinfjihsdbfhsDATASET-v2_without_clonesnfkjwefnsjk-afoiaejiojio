//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 100
#define BACKUP_DIR "backup/"

struct File {
    char name[MAX_FILE_NAME_LENGTH];
    time_t last_modified;
};

int main() {
    FILE *file;
    char line[1024];
    char file_name[MAX_FILE_NAME_LENGTH];
    struct File files[MAX_FILES];
    int num_files = 0;
    time_t current_time;

    // Get current time
    time(&current_time);

    // Open input file
    file = fopen("file_list.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file_list.txt\n");
        exit(1);
    }

    // Read file list
    while (fgets(line, 1024, file)!= NULL) {
        if (num_files >= MAX_FILES) {
            printf("Error: too many files\n");
            exit(1);
        }
        strcpy(file_name, line);
        files[num_files].last_modified = current_time;
        num_files++;
    }

    // Close input file
    fclose(file);

    // Backup files
    for (int i = 0; i < num_files; i++) {
        char backup_file_name[MAX_FILE_NAME_LENGTH + 10];
        strcpy(backup_file_name, BACKUP_DIR);
        strcat(backup_file_name, files[i].name);
        strcat(backup_file_name, ".bak");

        if (rename(files[i].name, backup_file_name)!= 0) {
            printf("Error: could not backup %s\n", files[i].name);
            exit(1);
        }
    }

    printf("Backup complete.\n");

    return 0;
}