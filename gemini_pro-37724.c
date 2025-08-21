//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1024

// Structure to hold file data
typedef struct {
    char name[256];
    char data[MAX_FILE_SIZE];
    size_t size;
} file_t;

// Function to create a new file
file_t* create_file(char* name) {
    file_t* file = malloc(sizeof(file_t));
    if (file == NULL) {
        return NULL;
    }

    strcpy(file->name, name);
    file->size = 0;

    return file;
}

// Function to open an existing file
file_t* open_file(char* name) {
    FILE* fp = fopen(name, "r");
    if (fp == NULL) {
        return NULL;
    }

    file_t* file = malloc(sizeof(file_t));
    if (file == NULL) {
        fclose(fp);
        return NULL;
    }

    strcpy(file->name, name);
    file->size = fread(file->data, 1, MAX_FILE_SIZE, fp);
    fclose(fp);

    return file;
}

// Function to save a file
int save_file(file_t* file) {
    FILE* fp = fopen(file->name, "w");
    if (fp == NULL) {
        return -1;
    }

    fwrite(file->data, 1, file->size, fp);
    fclose(fp);

    return 0;
}

// Function to close a file
void close_file(file_t* file) {
    free(file);
}

// Function to create a new backup
int create_backup(char* name) {
    file_t* file = open_file(name);
    if (file == NULL) {
        return -1;
    }

    char backup_name[256];
    sprintf(backup_name, "%s.%s.bak", file->name, ctime(&time));

    file_t* backup = create_file(backup_name);
    if (backup == NULL) {
        close_file(file);
        return -1;
    }

    memcpy(backup->data, file->data, file->size);
    backup->size = file->size;

    int result = save_file(backup);
    close_file(backup);
    close_file(file);

    return result;
}

// Function to restore a backup
int restore_backup(char* name) {
    char backup_name[256];
    sprintf(backup_name, "%s.%s.bak", name, ctime(&time));

    file_t* backup = open_file(backup_name);
    if (backup == NULL) {
        return -1;
    }

    file_t* file = open_file(name);
    if (file == NULL) {
        close_file(backup);
        return -1;
    }

    memcpy(file->data, backup->data, backup->size);
    file->size = backup->size;

    int result = save_file(file);
    close_file(file);
    close_file(backup);

    return result;
}

int main() {
    // Create a new file
    file_t* file1 = create_file("file1.txt");
    if (file1 == NULL) {
        return -1;
    }

    // Save the file
    save_file(file1);

    // Create a backup of the file
    create_backup(file1->name);

    // Modify the file
    strcpy(file1->data, "Hello, world!");
    file1->size = 13;
    save_file(file1);

    // Restore the file from the backup
    restore_backup(file1->name);

    // Close the file
    close_file(file1);

    return 0;
}