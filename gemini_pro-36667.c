//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH_LENGTH 1024
#define MAX_FILE_SIZE 1024 * 1024 * 1024  // 1 GB

struct file_metadata {
    char path[MAX_PATH_LENGTH];
    size_t size;
    time_t last_modified;
};

struct file_list {
    struct file_metadata* files;
    size_t count;
};

struct file_list* scan_directory(const char* path) {
    struct file_list* files = malloc(sizeof(struct file_list));
    if (!files) {
        return NULL;
    }
    files->files = NULL;
    files->count = 0;

    DIR* dir = opendir(path);
    if (!dir) {
        free(files);
        return NULL;
    }

    struct dirent* entry;
    while ((entry = readdir(dir))) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char full_path[MAX_PATH_LENGTH];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        struct stat file_stat;
        if (stat(full_path, &file_stat) != 0) {
            continue;
        }

        if (file_stat.st_size > MAX_FILE_SIZE) {
            continue;
        }

        struct file_metadata* file = malloc(sizeof(struct file_metadata));
        if (!file) {
            free_file_list(files);
            closedir(dir);
            return NULL;
        }

        strcpy(file->path, full_path);
        file->size = file_stat.st_size;
        file->last_modified = file_stat.st_mtime;

        files->count++;
        files->files = realloc(files->files, sizeof(struct file_metadata) * files->count);
        if (!files->files) {
            free(file);
            free_file_list(files);
            closedir(dir);
            return NULL;
        }
        files->files[files->count - 1] = *file;
    }

    closedir(dir);

    return files;
}

void free_file_list(struct file_list* files) {
    if (!files) {
        return;
    }
    if (files->files) {
        free(files->files);
    }
    free(files);
}

int recover_files(struct file_list* files) {
    if (!files) {
        return -1;
    }

    for (size_t i = 0; i < files->count; i++) {
        struct file_metadata* file = &files->files[i];

        // Open the source file
        FILE* source_file = fopen(file->path, "rb");
        if (!source_file) {
            continue;
        }

        // Generate a new file name
        char new_file_name[MAX_PATH_LENGTH];
        snprintf(new_file_name, sizeof(new_file_name), "recovered_%s", file->path);

        // Open the destination file
        FILE* destination_file = fopen(new_file_name, "wb");
        if (!destination_file) {
            fclose(source_file);
            continue;
        }

        // Copy the contents of the source file to the destination file
        char buffer[4096];
        size_t bytes_read;
        while ((bytes_read = fread(buffer, 1, sizeof(buffer), source_file)) > 0) {
            if (fwrite(buffer, 1, bytes_read, destination_file) != bytes_read) {
                fclose(source_file);
                fclose(destination_file);
                continue;
            }
        }

        // Close the files
        fclose(source_file);
        fclose(destination_file);
    }

    return 0;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct file_list* files = scan_directory(argv[1]);
    if (!files) {
        fprintf(stderr, "Error: Could not scan directory\n");
        return EXIT_FAILURE;
    }

    int recovery_status = recover_files(files);
    if (recovery_status != 0) {
        fprintf(stderr, "Error: Could not recover files\n");
        free_file_list(files);
        return EXIT_FAILURE;
    }

    free_file_list(files);

    return EXIT_SUCCESS;
}