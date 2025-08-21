//GEMINI-pro DATASET v1.0 Category: Disk space analyzer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <limits.h>

typedef struct {
    size_t size;
    char *path;
} file_info_t;

int compare_file_info(const void *a, const void *b) {
    file_info_t *fa = (file_info_t *)a;
    file_info_t *fb = (file_info_t *)b;
    return (int)(fb->size - fa->size);
}

void scan_directory(const char *path, file_info_t **files, size_t *num_files) {
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char *full_path = malloc(strlen(path) + strlen(entry->d_name) + 2);
        sprintf(full_path, "%s/%s", path, entry->d_name);

        struct stat st;
        if (lstat(full_path, &st) == -1) {
            perror("lstat");
            free(full_path);
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            scan_directory(full_path, files, num_files);
        } else {
            file_info_t *file = malloc(sizeof(file_info_t));
            file->size = st.st_size;
            file->path = full_path;
            files[*num_files] = file;
            (*num_files)++;
        }
    }

    closedir(dir);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    size_t num_files = 0;
    file_info_t **files = malloc(sizeof(file_info_t *) * LONG_MAX);

    scan_directory(argv[1], files, &num_files);

    qsort(files, num_files, sizeof(file_info_t), compare_file_info);

    for (size_t i = 0; i < num_files; i++) {
        printf("%zu %s\n", files[i]->size, files[i]->path);
        free(files[i]->path);
        free(files[i]);
    }

    free(files);

    return EXIT_SUCCESS;
}