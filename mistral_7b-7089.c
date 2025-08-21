//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BACKUP_DIR "backup"
#define MAX_LEN 256
#define BUF_SIZE 1024

int create_backup(char *file_path, char *backup_path) {
    char src[MAX_LEN], dest[MAX_LEN];
    int ret;
    struct stat st;

    strcpy(src, file_path);
    strcat(src, ":");
    strcpy(dest, backup_path);
    strcat(dest, "/");
    strcat(dest, strrchr(src, '/') + 1);
    strcat(dest, "_bak");

    if (stat(backup_path, &st) == -1) {
        mkdir(backup_path, 0755);
    }

    ret = rename(src, dest);
    if (ret != 0) {
        perror("Failed to create backup");
        return 1;
    }

    return 0;
}

void backup_file(char *file_path) {
    char backup_path[MAX_LEN];

    getcwd(backup_path, MAX_LEN);
    strcat(backup_path, "/");
    strcat(backup_path, BACKUP_DIR);
    strcat(backup_path, "/");

    create_backup(file_path, backup_path);
}

int main(int argc, char **argv) {
    int i;

    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        exit(1);
    }

    for (i = 1; i < argc; i++) {
        backup_file(argv[i]);
    }

    printf("Backed up files: %s\n", BACKUP_DIR);

    return 0;
}