//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH_LENGTH 1024
#define FILE_TYPE_COUNT 4

typedef struct {
    char *extension;
    long total_size;
    int count;
} FileType;

void initialize_file_types(FileType file_types[]) {
    file_types[0].extension = "txt";
    file_types[1].extension = "jpg";
    file_types[2].extension = "png";
    file_types[3].extension = "other";
    for (int i = 0; i < FILE_TYPE_COUNT; i++) {
        file_types[i].total_size = 0;
        file_types[i].count = 0;
    }
}

const char *get_file_extension(const char *filename) {
    const char *ext = strrchr(filename, '.');
    return ext ? ext + 1 : "other";
}

void analyze_directory(const char *path, FileType file_types[]) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_info;

    if ((dir = opendir(path)) == NULL) {
        perror("Unable to open directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char full_path[MAX_PATH_LENGTH];
            snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

            if (stat(full_path, &file_info) == 0 && S_ISREG(file_info.st_mode)) {
                const char *ext = get_file_extension(entry->d_name);
                int found = 0;

                for (int i = 0; i < FILE_TYPE_COUNT; i++) {
                    if (strcmp(ext, file_types[i].extension) == 0) {
                        file_types[i].total_size += file_info.st_size;
                        file_types[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    file_types[FILE_TYPE_COUNT - 1].total_size += file_info.st_size; // Other files
                    file_types[FILE_TYPE_COUNT - 1].count++;
                }
            }
        }
    }
    
    closedir(dir);
}

void print_report(FileType file_types[]) {
    printf("%-10s %-10s %-10s\n", "Type", "Count", "Total Size (Bytes)");
    printf("-------------------------------------------\n");
    for (int i = 0; i < FILE_TYPE_COUNT; i++) {
        printf("%-10s %-10d %-10ld\n", file_types[i].extension, file_types[i].count, file_types[i].total_size);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FileType file_types[FILE_TYPE_COUNT];
    initialize_file_types(file_types);
    
    analyze_directory(argv[1], file_types);
    print_report(file_types);

    return EXIT_SUCCESS;
}