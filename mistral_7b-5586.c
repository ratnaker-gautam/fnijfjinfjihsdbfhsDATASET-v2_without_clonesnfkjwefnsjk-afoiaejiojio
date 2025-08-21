//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>

#define BACKUP_DIR "backup"
#define BACKUP_EXT ".bkp"

typedef struct FileBackup {
    char name[256];
    char backup_name[256];
    struct FileBackup *next;
} FileBackup;

FileBackup *backup_list = NULL;

void create_backup(const char *filename) {
    FILE *src, *dest;
    struct stat src_stat;
    int fd;
    char src_buf[1024], dest_buf[1024];
    struct tm *timestamp;
    char backup_name[256];

    stat(filename, &src_stat);

    if (access(BACKUP_DIR, F_OK) != 0) {
        mkdir(BACKUP_DIR, 0755);
    }

    strcpy(backup_name, BACKUP_DIR "/");
    strcat(backup_name, filename);
    strcat(backup_name, BACKUP_EXT);

    src = fopen(filename, "rb");
    dest = fopen(backup_name, "wb");

    if (src == NULL || dest == NULL) {
        perror("Error opening files");
        return;
    }

    fd = open(backup_name, O_RDONLY);
    fstat(fd, &src_stat);
    close(fd);

    timestamp = localtime(&src_stat.st_mtime);

    strftime(dest_buf, sizeof(dest_buf), "%Y-%m-%d-%H%M%S", timestamp);
    strcat(backup_name, dest_buf);

    while (fread(src_buf, 1, sizeof(src_buf), src) > 0) {
        fwrite(src_buf, 1, sizeof(src_buf), dest);
    }

    fclose(src);
    fclose(dest);

    FileBackup *new_backup = (FileBackup *) malloc(sizeof(FileBackup));

    strcpy(new_backup->name, filename);
    strcpy(new_backup->backup_name, backup_name);
    new_backup->next = backup_list;
    backup_list = new_backup;
}

void list_backups() {
    FileBackup *current = backup_list;

    printf("Backups:\n");

    while (current != NULL) {
        printf("%s -> %s\n", current->name, current->backup_name);
        current = current->next;
    }
}

int main(int argc, char **argv) {
    int i;

    if (argc < 2) {
        printf("Usage: %s <file> [<file> ...]\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        create_backup(argv[i]);
    }

    list_backups();

    return 0;
}