//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>

// Function to compare two files
int compareFiles(const char *path1, const char *path2) {
    int fd1 = open(path1, O_RDONLY);
    int fd2 = open(path2, O_RDONLY);
    char buffer[1024];
    int bytes_read1 = read(fd1, buffer, sizeof(buffer));
    int bytes_read2 = read(fd2, buffer, sizeof(buffer));
    int diff_bytes = bytes_read1 - bytes_read2;
    if (diff_bytes > 0) {
        printf("%s is newer than %s\n", path1, path2);
    } else if (diff_bytes < 0) {
        printf("%s is older than %s\n", path1, path2);
    } else {
        printf("%s and %s are identical\n", path1, path2);
    }
    close(fd1);
    close(fd2);
    return 0;
}

// Function to synchronize two directories
int syncDirectories(const char *dir1, const char *dir2) {
    struct dirent *ent1;
    struct stat st1;
    DIR *dir1_p = opendir(dir1);
    if (dir1_p == NULL) {
        printf("Failed to open directory %s\n", dir1);
        return -1;
    }
    DIR *dir2_p = opendir(dir2);
    if (dir2_p == NULL) {
        printf("Failed to open directory %s\n", dir2);
        return -1;
    }
    while ((ent1 = readdir(dir1_p))) {
        char path1[256];
        sprintf(path1, "%s/%s", dir1, ent1->d_name);
        stat(path1, &st1);
        if (S_ISDIR(st1.st_mode)) {
            syncDirectories(path1, dir2);
        } else {
            char path2[256];
            sprintf(path2, "%s/%s", dir2, ent1->d_name);
            compareFiles(path1, path2);
        }
    }
    closedir(dir1_p);
    closedir(dir2_p);
    return 0;
}

int main() {
    const char *dir1 = "source_dir";
    const char *dir2 = "destination_dir";
    syncDirectories(dir1, dir2);
    return 0;
}