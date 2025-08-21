//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/time.h>
#include <time.h>

#define BUFFER_SIZE 1024

struct file {
    char *name;
    char *path;
    off_t size;
    time_t mtime;
    struct file *next;
};

struct backup {
    char *name;
    char *path;
    struct file *files;
    struct backup *next;
};

struct backup *backups;

void add_file(struct file **files, char *name, char *path, off_t size, time_t mtime)
{
    struct file *file = malloc(sizeof(struct file));
    file->name = strdup(name);
    file->path = strdup(path);
    file->size = size;
    file->mtime = mtime;
    file->next = *files;
    *files = file;
}

void add_backup(struct backup **backups, char *name, char *path, struct file *files)
{
    struct backup *backup = malloc(sizeof(struct backup));
    backup->name = strdup(name);
    backup->path = strdup(path);
    backup->files = files;
    backup->next = *backups;
    *backups = backup;
}

int backup_file(char *name, char *path)
{
    int src, dst;
    char buf[BUFFER_SIZE];
    int len;

    /* Open the source file. */
    src = open(name, O_RDONLY);
    if (src < 0) {
        perror("open");
        return -1;
    }

    /* Create the destination file. */
    dst = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst < 0) {
        perror("open");
        close(src);
        return -1;
    }

    /* Copy the file. */
    while ((len = read(src, buf, BUFFER_SIZE)) > 0) {
        if (write(dst, buf, len) != len) {
            perror("write");
            close(src);
            close(dst);
            return -1;
        }
    }

    if (len < 0) {
        perror("read");
        close(src);
        close(dst);
        return -1;
    }

    /* Close the files. */
    close(src);
    close(dst);

    return 0;
}

int main(int argc, char *argv[])
{
    /* Check the arguments. */
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Backup the file. */
    if (backup_file(argv[1], argv[2]) < 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}