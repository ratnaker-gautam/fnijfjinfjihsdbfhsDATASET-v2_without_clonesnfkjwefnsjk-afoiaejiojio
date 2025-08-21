//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_NAME_LENGTH 256
#define MAX_NUM_FILES 1000

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    char backup_filename[MAX_FILE_NAME_LENGTH];
    FILE *file;
} file_t;

void backup_file(file_t *file) {
    char backup_filename[MAX_FILE_NAME_LENGTH];
    strcpy(backup_filename, file->filename);
    strcat(backup_filename, ".bak");
    FILE *backup_file = fopen(backup_filename, "w");
    if (backup_file == NULL) {
        printf("Error: could not create backup file %s\n", backup_filename);
        return;
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file->file)!= NULL) {
        fputs(line, backup_file);
    }
    fclose(backup_file);
    printf("Backup of %s created: %s\n", file->filename, backup_filename);
}

int main() {
    file_t files[MAX_NUM_FILES];
    int num_files = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (num_files >= MAX_NUM_FILES) {
            printf("Error: maximum number of files reached\n");
            break;
        }
        char *filename = strtok(line, " ");
        if (filename == NULL) {
            printf("Error: invalid filename\n");
            continue;
        }
        strcpy(files[num_files].filename, filename);
        files[num_files].file = fopen(filename, "r+");
        if (files[num_files].file == NULL) {
            printf("Error: could not open file %s\n", filename);
            continue;
        }
        num_files++;
    }
    printf("Enter 'backup' to create backups of the files or 'exit' to quit\n");
    char command[MAX_LINE_LENGTH];
    while (fgets(command, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (strcasecmp(command, "backup") == 0) {
            for (int i = 0; i < num_files; i++) {
                backup_file(&files[i]);
            }
        } else if (strcasecmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }
    for (int i = 0; i < num_files; i++) {
        fclose(files[i].file);
    }
    return 0;
}