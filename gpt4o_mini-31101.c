//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_NAME_LEN 30
#define MAX_CONTENT_LEN 256

typedef struct {
    char name[MAX_NAME_LEN];
    char content[MAX_CONTENT_LEN];
    time_t created_at;
    time_t modified_at;
    int is_encrypted;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} VirtualDisk;

void initialize_disk(VirtualDisk *disk) {
    disk->file_count = 0;
}

void encrypt_content(char *content) {
    for (int i = 0; content[i] != '\0'; i++) {
        content[i] ^= 0xAA; // Simple XOR encryption
    }
}

void create_file(VirtualDisk *disk, const char *name, const char *content) {
    if (disk->file_count >= MAX_FILES) {
        printf("Disk is full! Can't create more files.\n");
        return;
    }
    
    File *new_file = &disk->files[disk->file_count++];
    strncpy(new_file->name, name, MAX_NAME_LEN);
    strncpy(new_file->content, content, MAX_CONTENT_LEN);
    new_file->created_at = time(NULL);
    new_file->modified_at = new_file->created_at;
    new_file->is_encrypted = 0; // Default to not encrypted

    printf("File '%s' created successfully.\n", name);
}

void delete_file(VirtualDisk *disk, const char *name) {
    for (int i = 0; i < disk->file_count; i++) {
        if (strcmp(disk->files[i].name, name) == 0) {
            printf("Deleting file '%s'...\n", name);
            for (int j = i; j < disk->file_count - 1; j++) {
                disk->files[j] = disk->files[j + 1];
            }
            disk->file_count--;
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void edit_file(VirtualDisk *disk, const char *name, const char *new_content) {
    for (int i = 0; i < disk->file_count; i++) {
        if (strcmp(disk->files[i].name, name) == 0) {
            strncpy(disk->files[i].content, new_content, MAX_CONTENT_LEN);
            disk->files[i].modified_at = time(NULL);
            printf("File '%s' updated successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void encrypt_file(VirtualDisk *disk, const char *name) {
    for (int i = 0; i < disk->file_count; i++) {
        if (strcmp(disk->files[i].name, name) == 0) {
            encrypt_content(disk->files[i].content);
            disk->files[i].is_encrypted = 1;
            printf("File '%s' encrypted.\n", name);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void list_files(const VirtualDisk *disk) {
    if (disk->file_count == 0) {
        printf("No files in disk.\n");
        return;
    }
    printf("Files in Virtual Disk:\n");
    for (int i = 0; i < disk->file_count; i++) {
        printf(" - %s (Encrypted: %s)\n", disk->files[i].name, disk->files[i].is_encrypted ? "Yes" : "No");
    }
}

void display_file(const VirtualDisk *disk, const char *name) {
    for (int i = 0; i < disk->file_count; i++) {
        if (strcmp(disk->files[i].name, name) == 0) {
            printf("File: %s\n", disk->files[i].name);
            printf("Content: %s\n", disk->files[i].content);
            printf("Created at: %s", ctime(&disk->files[i].created_at));
            printf("Last modified at: %s", ctime(&disk->files[i].modified_at));
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

int main() {
    VirtualDisk disk;
    initialize_disk(&disk);
    
    create_file(&disk, "NeonPaths.txt", "Welcome to the Neon District. Hack the matrix!");
    create_file(&disk, "CyberSecrets.dat", "Data is illusion, but secrets are reality.");
    list_files(&disk);
    
    display_file(&disk, "NeonPaths.txt");
    edit_file(&disk, "NeonPaths.txt", "Updated content in darkness.");
    encrypt_file(&disk, "CyberSecrets.dat");
    
    list_files(&disk);
    display_file(&disk, "CyberSecrets.dat");
    
    delete_file(&disk, "NeonPaths.txt");
    list_files(&disk);
    
    return 0;
}