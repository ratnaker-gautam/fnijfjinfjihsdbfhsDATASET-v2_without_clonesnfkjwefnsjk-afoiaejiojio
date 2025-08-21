//MISTRAL-7B DATASET v1.0 Category: Disk space analyzer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <math.h>

typedef struct {
    char name[256];
    off_t size;
} File;

double log2(double x) {
    return log(x) / log(2.0);
}

void analyze_directory(const char *path, File *files, int *num_files, off_t *total_size) {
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

        char filepath[256];
        snprintf(filepath, sizeof(filepath), "%s/%s", path, entry->d_name);
        struct stat st;
        if (stat(filepath, &st) == -1) {
            perror("stat");
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            analyze_directory(filepath, files, num_files, total_size);
        } else {
            File file = {entry->d_name, st.st_size};
            files = realloc(files, sizeof(File) * (*num_files + 1));
            files[*num_files] = file;
            *num_files += 1;
            *total_size += st.st_size;
        }
    }

    closedir(dir);
}

int main() {
    File *files = NULL;
    int num_files = 0;
    off_t total_size = 0;

    analyze_directory("/", files, &num_files, &total_size);

    printf("Total size of files in root directory: %lld bytes\n", (long long)total_size);
    printf("Number of files: %d\n", num_files);

    printf("\nFile size distribution (log2 scale):\n");

    int bins = 10;
    double bin_size = log2(total_size / (double)num_files);
    for (int i = 0; i < bins; i++) {
        double lower_bound = pow(2, i * bin_size);
        double upper_bound = pow(2, (i + 1) * bin_size);
        int num_files_in_bin = 0;

        for (int j = 0; j < num_files; j++) {
            if (log2(files[j].size) < upper_bound && log2(files[j].size) >= lower_bound) {
                num_files_in_bin += 1;
            }
        }

        double proportion = (double)num_files_in_bin / num_files;
        printf("Files with size between %lld bytes and %lld bytes: %d (%5.2f%%)\n",
               (long long)pow(2, i * bin_size), (long long)pow(2, (i + 1) * bin_size),
               num_files_in_bin, proportion * 100.0);
    }

    free(files);

    return 0;
}