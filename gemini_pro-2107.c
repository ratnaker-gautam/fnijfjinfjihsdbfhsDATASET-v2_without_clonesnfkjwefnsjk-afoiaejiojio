//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 1000
#define MAX_FILE_SIZE 1000000
#define MAX_BACKUP_NAME_SIZE 100

typedef struct {
    char name[MAX_FILE_SIZE];
    char data[MAX_FILE_SIZE];
    time_t timestamp;
} file_t;

typedef struct {
    char name[MAX_BACKUP_NAME_SIZE];
    file_t files[MAX_FILES];
    int num_files;
} backup_t;

void print_file(file_t *file) {
    printf("Name: %s\n", file->name);
    printf("Data: %s\n", file->data);
    printf("Timestamp: %s\n", ctime(&file->timestamp));
}

void print_backup(backup_t *backup) {
    printf("Name: %s\n", backup->name);
    printf("Number of files: %d\n", backup->num_files);
    for (int i = 0; i < backup->num_files; i++) {
        print_file(&backup->files[i]);
    }
}

int main() {
    // Create a new backup
    backup_t backup;
    strcpy(backup.name, "MyBackup");
    backup.num_files = 0;

    // Add a file to the backup
    file_t file;
    strcpy(file.name, "myfile.txt");
    strcpy(file.data, "This is my file data");
    file.timestamp = time(NULL);
    backup.files[backup.num_files] = file;
    backup.num_files++;

    // Print the backup
    print_backup(&backup);

    return 0;
}