//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 100

// File structure
typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char contents[10000];
    int size;
} File;

// File backup system
typedef struct {
    File files[MAX_FILES];
    int num_files;
} FileBackupSystem;

// Functions
FileBackupSystem* create_file_backup_system();
void add_file(FileBackupSystem* system, File* file);
void remove_file(FileBackupSystem* system, char* name);
File* get_file(FileBackupSystem* system, char* name);
void save_backup(FileBackupSystem* system, char* filename);
void load_backup(FileBackupSystem* system, char* filename);

// Main function
int main() {
    // Create a file backup system
    FileBackupSystem* system = create_file_backup_system();

    // Add some files to the system
    File file1 = {"file1.txt", "Hello, world!", 12};
    add_file(system, &file1);
    File file2 = {"file2.txt", "This is another file.", 19};
    add_file(system, &file2);

    // Get a file from the system
    File* file3 = get_file(system, "file2.txt");
    if (file3 != NULL) {
        printf("File name: %s\n", file3->name);
        printf("File contents: %s\n", file3->contents);
    } else {
        printf("File not found.\n");
    }

    // Save the backup
    save_backup(system, "backup.txt");

    // Load the backup
    load_backup(system, "backup.txt");

    // Remove a file from the system
    remove_file(system, "file1.txt");

    // Print the files in the system
    for (int i = 0; i < system->num_files; i++) {
        printf("%s\n", system->files[i].name);
    }

    // Free the file backup system
    free(system);

    return 0;
}

// Create a file backup system
FileBackupSystem* create_file_backup_system() {
    FileBackupSystem* system = malloc(sizeof(FileBackupSystem));
    system->num_files = 0;
    return system;
}

// Add a file to the system
void add_file(FileBackupSystem* system, File* file) {
    if (system->num_files < MAX_FILES) {
        system->files[system->num_files] = *file;
        system->num_files++;
    } else {
        printf("Error: File backup system is full.\n");
    }
}

// Remove a file from the system
void remove_file(FileBackupSystem* system, char* name) {
    for (int i = 0; i < system->num_files; i++) {
        if (strcmp(system->files[i].name, name) == 0) {
            for (int j = i; j < system->num_files - 1; j++) {
                system->files[j] = system->files[j + 1];
            }
            system->num_files--;
        }
    }
}

// Get a file from the system
File* get_file(FileBackupSystem* system, char* name) {
    for (int i = 0; i < system->num_files; i++) {
        if (strcmp(system->files[i].name, name) == 0) {
            return &system->files[i];
        }
    }
    return NULL;
}

// Save the backup
void save_backup(FileBackupSystem* system, char* filename) {
    FILE* file = fopen(filename, "w");
    if (file != NULL) {
        fwrite(&system->num_files, sizeof(int), 1, file);
        for (int i = 0; i < system->num_files; i++) {
            fwrite(&system->files[i].name, sizeof(char), MAX_FILE_NAME_LENGTH, file);
            fwrite(&system->files[i].contents, sizeof(char), system->files[i].size, file);
        }
        fclose(file);
    } else {
        printf("Error: Could not open file for writing.\n");
    }
}

// Load the backup
void load_backup(FileBackupSystem* system, char* filename) {
    FILE* file = fopen(filename, "r");
    if (file != NULL) {
        fread(&system->num_files, sizeof(int), 1, file);
        for (int i = 0; i < system->num_files; i++) {
            fread(&system->files[i].name, sizeof(char), MAX_FILE_NAME_LENGTH, file);
            fread(&system->files[i].contents, sizeof(char), system->files[i].size, file);
        }
        fclose(file);
    } else {
        printf("Error: Could not open file for reading.\n");
    }
}