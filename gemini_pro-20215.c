//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define MAX_FILES 100
#define MAX_FILE_SIZE 1024
#define MAX_BACKUP_SIZE 10240

// Data structures
typedef struct {
    char name[32];
    char contents[MAX_FILE_SIZE];
    size_t size;
    time_t timestamp;
} File;

typedef struct {
    File files[MAX_FILES];
    size_t num_files;
    size_t size;
    time_t timestamp;
} Backup;

// Function prototypes
void create_backup(const char *backup_name, const File *files, size_t num_files);
void restore_backup(const char *backup_name, File *files, size_t *num_files);

// Main function
int main() {
    // Create some sample files
    File files[] = {
        {"file1.txt", "Hello, world!", 13, time(NULL)},
        {"file2.txt", "This is a test file.", 20, time(NULL)},
        {"file3.txt", "This is another test file.", 25, time(NULL)}
    };
    size_t num_files = sizeof(files) / sizeof(files[0]);

    // Create a backup of the files
    create_backup("my_backup.bin", files, num_files);

    // Restore the backup to a new set of files
    File restored_files[MAX_FILES];
    size_t restored_num_files;
    restore_backup("my_backup.bin", restored_files, &restored_num_files);

    // Print the restored files
    for (size_t i = 0; i < restored_num_files; i++) {
        printf("%s (%zu bytes, %s)\n", restored_files[i].name, restored_files[i].size, ctime(&restored_files[i].timestamp));
    }

    return 0;
}

// Function definitions

void create_backup(const char *backup_name, const File *files, size_t num_files) {
    // Open the backup file for writing
    FILE *backup_file = fopen(backup_name, "wb");
    if (backup_file == NULL) {
        perror("fopen");
        exit(1);
    }

    // Write the number of files to the backup file
    fwrite(&num_files, sizeof(num_files), 1, backup_file);

    // Write each file to the backup file
    for (size_t i = 0; i < num_files; i++) {
        fwrite(&files[i], sizeof(files[i]), 1, backup_file);
    }

    // Close the backup file
    fclose(backup_file);
}

void restore_backup(const char *backup_name, File *files, size_t *num_files) {
    // Open the backup file for reading
    FILE *backup_file = fopen(backup_name, "rb");
    if (backup_file == NULL) {
        perror("fopen");
        exit(1);
    }

    // Read the number of files from the backup file
    fread(num_files, sizeof(*num_files), 1, backup_file);

    // Read each file from the backup file
    for (size_t i = 0; i < *num_files; i++) {
        fread(&files[i], sizeof(files[i]), 1, backup_file);
    }

    // Close the backup file
    fclose(backup_file);
}