//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 20

typedef struct {
    char name[FILENAME_LENGTH];
    char content[256];
    time_t created_at;
    int is_deleted;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Cannot create more files. Maximum limit reached.\n");
        return;
    }
    strncpy(fs->files[fs->file_count].name, name, FILENAME_LENGTH - 1);
    strncpy(fs->files[fs->file_count].content, content, 255);
    fs->files[fs->file_count].created_at = time(NULL);
    fs->files[fs->file_count].is_deleted = 0;
    fs->file_count++;
    printf("File '%s' created successfully!\n", name);
}

void read_file(const FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_deleted) {
            printf("Reading file '%s':\n%s\n", fs->files[i].name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found or has been deleted.\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_deleted) {
            fs->files[i].is_deleted = 1;
            printf("File '%s' deleted successfully!\n", name);
            return;
        }
    }
    printf("File '%s' not found, cannot delete.\n", name);
}

void list_files(const FileSystem *fs) {
    printf("Listing files in the filesystem:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (!fs->files[i].is_deleted) {
            printf("- %s (created at: %s)", fs->files[i].name, ctime(&fs->files[i].created_at));
        }
    }
}

void find_missing_files(const FileSystem *fs, const char *missing_name) {
    int found = 0;
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, missing_name) == 0 && fs->files[i].is_deleted) {
            found = 1;
            printf("The file '%s' is missing! It was created at: %s", fs->files[i].name, ctime(&fs->files[i].created_at));
            break;
        }
    }
    if (!found) {
        printf("The file '%s' has not been found in the deleted files.\n", missing_name);
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);

    create_file(&fs, "the_adventures_of_sherlock_holmes.txt", "A classic work about the adventures of Sherlock Holmes.");
    create_file(&fs, "the_mysterious_affair_at_styles.txt", "The first novel featuring Hercule Poirot.");
    
    read_file(&fs, "the_adventures_of_sherlock_holmes.txt");
    read_file(&fs, "the_mysterious_affair_at_styles.txt");
    
    list_files(&fs);
    
    delete_file(&fs, "the_adventures_of_sherlock_holmes.txt");
    
    list_files(&fs);
    
    find_missing_files(&fs, "the_adventures_of_sherlock_holmes.txt");
    
    return 0;
}