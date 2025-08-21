//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File backup system introspective example

// Constants
#define MAX_FILES 10
#define MAX_FILE_NAME_LENGTH 256
#define MAX_BUFFER_SIZE 1024

// Data structures
typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    size_t size;
    char *data;
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
} BackupSystem;

// Function prototypes
void create_backup_system(BackupSystem *backup_system);
void destroy_backup_system(BackupSystem *backup_system);
int add_file_to_backup_system(BackupSystem *backup_system, const char *file_name);
int remove_file_from_backup_system(BackupSystem *backup_system, const char *file_name);
int restore_file_from_backup_system(BackupSystem *backup_system, const char *file_name);
void print_backup_system(BackupSystem *backup_system);

// Main function
int main() {
    // Create a backup system
    BackupSystem backup_system;
    create_backup_system(&backup_system);

    // Add some files to the backup system
    add_file_to_backup_system(&backup_system, "file1.txt");
    add_file_to_backup_system(&backup_system, "file2.txt");
    add_file_to_backup_system(&backup_system, "file3.txt");

    // Print the backup system
    print_backup_system(&backup_system);

    // Restore a file from the backup system
    restore_file_from_backup_system(&backup_system, "file2.txt");

    // Remove a file from the backup system
    remove_file_from_backup_system(&backup_system, "file1.txt");

    // Print the backup system
    print_backup_system(&backup_system);

    // Destroy the backup system
    destroy_backup_system(&backup_system);

    return 0;
}

// Function definitions

void create_backup_system(BackupSystem *backup_system) {
    backup_system->num_files = 0;
}

void destroy_backup_system(BackupSystem *backup_system) {
    for (int i = 0; i < backup_system->num_files; i++) {
        free(backup_system->files[i].data);
    }
}

int add_file_to_backup_system(BackupSystem *backup_system, const char *file_name) {
    // Check if the backup system is full
    if (backup_system->num_files == MAX_FILES) {
        return -1;
    }

    // Open the file
    FILE *file = fopen(file_name, "rb");
    if (file == NULL) {
        return -1;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for the file data
    char *file_data = malloc(file_size);
    if (file_data == NULL) {
        fclose(file);
        return -1;
    }

    // Read the file data
    fread(file_data, 1, file_size, file);
    fclose(file);

    // Add the file to the backup system
    strcpy(backup_system->files[backup_system->num_files].name, file_name);
    backup_system->files[backup_system->num_files].size = file_size;
    backup_system->files[backup_system->num_files].data = file_data;
    backup_system->num_files++;

    return 0;
}

int remove_file_from_backup_system(BackupSystem *backup_system, const char *file_name) {
    // Find the file in the backup system
    int file_index = -1;
    for (int i = 0; i < backup_system->num_files; i++) {
        if (strcmp(backup_system->files[i].name, file_name) == 0) {
            file_index = i;
            break;
        }
    }

    // Check if the file was found
    if (file_index == -1) {
        return -1;
    }

    // Remove the file from the backup system
    free(backup_system->files[file_index].data);
    for (int i = file_index; i < backup_system->num_files - 1; i++) {
        backup_system->files[i] = backup_system->files[i + 1];
    }
    backup_system->num_files--;

    return 0;
}

int restore_file_from_backup_system(BackupSystem *backup_system, const char *file_name) {
    // Find the file in the backup system
    int file_index = -1;
    for (int i = 0; i < backup_system->num_files; i++) {
        if (strcmp(backup_system->files[i].name, file_name) == 0) {
            file_index = i;
            break;
        }
    }

    // Check if the file was found
    if (file_index == -1) {
        return -1;
    }

    // Open the file
    FILE *file = fopen(file_name, "wb");
    if (file == NULL) {
        return -1;
    }

    // Write the file data
    fwrite(backup_system->files[file_index].data, 1, backup_system->files[file_index].size, file);
    fclose(file);

    return 0;
}

void print_backup_system(BackupSystem *backup_system) {
    printf("Backup system:\n");
    for (int i = 0; i < backup_system->num_files; i++) {
        printf("  %s (%zu bytes)\n", backup_system->files[i].name, backup_system->files[i].size);
    }
}