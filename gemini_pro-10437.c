//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>

#define BUF_SIZE 1024

int compare_files(const char *file1, const char *file2);
void copy_file(const char *src, const char *dst);
void sync_directories(const char *dir1, const char *dir2);

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dir1> <dir2>\n", argv[0]);
        return EXIT_FAILURE;
    }

    sync_directories(argv[1], argv[2]);

    return EXIT_SUCCESS;
}

int compare_files(const char *file1, const char *file2) {
    FILE *fp1, *fp2;
    char buf1[BUF_SIZE], buf2[BUF_SIZE];
    int result;

    fp1 = fopen(file1, "rb");
    if (fp1 == NULL) {
        perror("fopen");
        return -1;
    }

    fp2 = fopen(file2, "rb");
    if (fp2 == NULL) {
        perror("fopen");
        fclose(fp1);
        return -1;
    }

    while (1) {
        result = fread(buf1, 1, BUF_SIZE, fp1);
        if (result <= 0) {
            break;
        }

        result = fread(buf2, 1, BUF_SIZE, fp2);
        if (result <= 0) {
            break;
        }

        if (memcmp(buf1, buf2, result) != 0) {
            fclose(fp1);
            fclose(fp2);
            return 1;
        }
    }

    fclose(fp1);
    fclose(fp2);

    return 0;
}

void copy_file(const char *src, const char *dst) {
    FILE *fp1, *fp2;
    char buf[BUF_SIZE];
    int result;

    fp1 = fopen(src, "rb");
    if (fp1 == NULL) {
        perror("fopen");
        return;
    }

    fp2 = fopen(dst, "wb");
    if (fp2 == NULL) {
        perror("fopen");
        fclose(fp1);
        return;
    }

    while (1) {
        result = fread(buf, 1, BUF_SIZE, fp1);
        if (result <= 0) {
            break;
        }

        fwrite(buf, 1, result, fp2);
    }

    fclose(fp1);
    fclose(fp2);
}

void sync_directories(const char *dir1, const char *dir2) {
    DIR *dp1, *dp2;
    struct dirent *entry1, *entry2;
    char path1[PATH_MAX], path2[PATH_MAX];
    struct stat stat1, stat2;

    dp1 = opendir(dir1);
    if (dp1 == NULL) {
        perror("opendir");
        return;
    }

    dp2 = opendir(dir2);
    if (dp2 == NULL) {
        perror("opendir");
        closedir(dp1);
        return;
    }

    while (1) {
        entry1 = readdir(dp1);
        entry2 = readdir(dp2);

        if (entry1 == NULL && entry2 == NULL) {
            break;
        }

        if (entry1 == NULL) {
            snprintf(path2, PATH_MAX, "%s/%s", dir2, entry2->d_name);
            remove(path2);
            continue;
        }

        if (entry2 == NULL) {
            snprintf(path1, PATH_MAX, "%s/%s", dir1, entry1->d_name);
            copy_file(path1, path2);
            continue;
        }

        snprintf(path1, PATH_MAX, "%s/%s", dir1, entry1->d_name);
        snprintf(path2, PATH_MAX, "%s/%s", dir2, entry2->d_name);

        stat(path1, &stat1);
        stat(path2, &stat2);

        if (stat1.st_mtime > stat2.st_mtime) {
            copy_file(path1, path2);
        } else if (stat1.st_mtime < stat2.st_mtime) {
            copy_file(path2, path1);
        }
    }

    closedir(dp1);
    closedir(dp2);
}