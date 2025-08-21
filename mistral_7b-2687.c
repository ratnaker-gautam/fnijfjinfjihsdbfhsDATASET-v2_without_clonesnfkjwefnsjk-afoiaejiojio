//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>
#include <errno.h>
#include <sys/sysmacros.h>

#define BACKUP_DIR "backup_directory"
#define MAX_FILE_SIZE 1024 * 1024 * 1024
#define FILE_MAGIC 0xDEADBEEF

struct FileBackup {
    time_t last_modified;
    off_t file_size;
    char magic[4];
};

void mmap_and_backup(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    struct stat file_stat;
    fstat(fd, &file_stat);

    char *mapped_file = mmap(NULL, file_stat.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (mapped_file == MAP_FAILED) {
        perror("Error mapping file to memory");
        close(fd);
        return;
    }

    char backup_filename[1024];
    snprintf(backup_filename, sizeof(backup_filename), "%s/%s.bak", BACKUP_DIR, filename);

    int backup_fd = open(backup_filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (backup_fd < 0) {
        perror("Error creating backup file");
        munmap(mapped_file, file_stat.st_size);
        close(fd);
        return;
    }

    struct FileBackup backup;
    backup.last_modified = file_stat.st_mtime;
    backup.file_size = file_stat.st_size;
    memcpy(backup.magic, "DBEF", 4);

    write(backup_fd, &backup, sizeof(struct FileBackup));
    write(backup_fd, mapped_file, file_stat.st_size);

    close(backup_fd);
    munmap(mapped_file, file_stat.st_size);
    close(fd);

    printf("File '%s' has been backed up to '%s'.\n", filename, backup_filename);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file_to_backup>\n", argv[0]);
        return 1;
    }

    mmap_and_backup(argv[1]);

    return 0;
}