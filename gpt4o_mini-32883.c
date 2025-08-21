//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 32
#define CONTENT_LENGTH 256

typedef struct {
    char name[FILE_NAME_LENGTH];
    char content[CONTENT_LENGTH];
    time_t creation_time;
    int is_locked;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
    printf("Initializing Cyberpunk File System...\n");
    usleep(100000); // mimic processing time
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }

    File *new_file = &fs->files[fs->file_count++];
    strncpy(new_file->name, name, FILE_NAME_LENGTH);
    strncpy(new_file->content, content, CONTENT_LENGTH);
    new_file->creation_time = time(NULL);
    new_file->is_locked = 0;
    printf("File '%s' created.\n", new_file->name);
}

void lock_file(File *file) {
    file->is_locked = 1;
    printf("File '%s' is now locked.\n", file->name);
}

void unlock_file(File *file) {
    file->is_locked = 0;
    printf("File '%s' is now unlocked.\n", file->name);
}

void read_file(const File *file) {
    if (file->is_locked) {
        printf("Error: File '%s' is locked and cannot be read.\n", file->name);
        return;
    }
    printf("Reading File: %s\n", file->name);
    printf("Content: %s\n", file->content);
    printf("Created at: %s", ctime(&file->creation_time));
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Deleting file '%s'...\n", fs->files[i].name);
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void list_files(const FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s %s\n", fs->files[i].name, fs->files[i].is_locked ? "(Locked)" : "(Unlocked)");
    }
}

int main() {
    FileSystem my_fs;
    initialize_file_system(&my_fs);
    
    create_file(&my_fs, "neon_dreams.txt", "A tale of virtual realities and neon lights.");
    create_file(&my_fs, "hackers_manual.pdf", "Information on how to exploit the corporate overlords.");
    create_file(&my_fs, "cyber_song.mp3", "Synthesized beats and digital frequencies.");
    
    lock_file(&my_fs.files[1]);
    
    list_files(&my_fs);
    
    read_file(&my_fs.files[0]);
    read_file(&my_fs.files[1]);
    
    unlock_file(&my_fs.files[1]);
    read_file(&my_fs.files[1]);
    
    delete_file(&my_fs, "neon_dreams.txt");
    list_files(&my_fs);
    
    return 0;
}