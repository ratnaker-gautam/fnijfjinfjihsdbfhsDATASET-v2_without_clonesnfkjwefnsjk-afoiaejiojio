//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

// File structure
typedef struct file {
    char name[32];
    int size;
    char data[MAX_FILE_SIZE];
} file;

// File system
typedef struct file_system {
    file files[MAX_FILES];
    int num_files;
} file_system;

// Initialize file system
void init_file_system(file_system *fs) {
    fs->num_files = 0;
}

// Find file by name
file *find_file(file_system *fs, char *name) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            return &fs->files[i];
        }
    }
    return NULL;
}

// Create file
file *create_file(file_system *fs, char *name) {
    if (fs->num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached\n");
        return NULL;
    }
    file *f = &fs->files[fs->num_files++];
    strcpy(f->name, name);
    f->size = 0;
    return f;
}

// Delete file
void delete_file(file_system *fs, char *name) {
    file *f = find_file(fs, name);
    if (f == NULL) {
        printf("Error: File not found\n");
        return;
    }
    for (int i = 0; i < fs->num_files; i++) {
        if (&fs->files[i] == f) {
            fs->files[i] = fs->files[fs->num_files - 1];
            fs->num_files--;
            break;
        }
    }
}

// Write to file
void write_file(file *f, char *data, int size) {
    if (size > MAX_FILE_SIZE - f->size) {
        printf("Error: File size exceeded\n");
        return;
    }
    memcpy(f->data + f->size, data, size);
    f->size += size;
}

// Read from file
void read_file(file *f) {
    printf("%s:\n%s\n", f->name, f->data);
}

// Backup file system
void backup_file_system(file_system *fs, char *backup_file) {
    FILE *fp = fopen(backup_file, "wb");
    if (fp == NULL) {
        printf("Error: Could not open backup file\n");
        return;
    }
    fwrite(&fs->num_files, sizeof(int), 1, fp);
    for (int i = 0; i < fs->num_files; i++) {
        fwrite(&fs->files[i], sizeof(file), 1, fp);
    }
    fclose(fp);
}

// Restore file system from backup
void restore_file_system(file_system *fs, char *backup_file) {
    FILE *fp = fopen(backup_file, "rb");
    if (fp == NULL) {
        printf("Error: Could not open backup file\n");
        return;
    }
    fread(&fs->num_files, sizeof(int), 1, fp);
    for (int i = 0; i < fs->num_files; i++) {
        fread(&fs->files[i], sizeof(file), 1, fp);
    }
    fclose(fp);
}

// Main function
int main() {
    file_system fs;
    init_file_system(&fs);

    // Create some files
    file *f1 = create_file(&fs, "file1.txt");
    write_file(f1, "This is file 1", 13);
    file *f2 = create_file(&fs, "file2.txt");
    write_file(f2, "This is file 2", 13);

    // Read the files
    read_file(f1);
    read_file(f2);

    // Backup the file system
    backup_file_system(&fs, "backup.bin");

    // Delete the files
    delete_file(&fs, "file1.txt");
    delete_file(&fs, "file2.txt");

    // Restore the file system from backup
    restore_file_system(&fs, "backup.bin");

    // Read the files again
    read_file(f1);
    read_file(f2);

    return 0;
}