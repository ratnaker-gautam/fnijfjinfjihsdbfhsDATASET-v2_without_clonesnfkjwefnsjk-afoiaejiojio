//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_FILENAME_LENGTH 256
#define BACKUP_DIR "backupland"
#define BACKUP_EXT ".surreal"

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    int is_backed_up;
} FileInfo;

void print_surreal_message() {
    printf("The file has been transported to the land of dreams,\n");
    printf("where the grass is made of paper and the trees sing lullabies.\n");
    printf("Do not worry, it will return to reality soon.\n");
}

void backup_file(char *filename) {
    int fd, ret;
    char backup_filename[MAX_FILENAME_LENGTH];
    FileInfo *file_info;

    strcpy(backup_filename, BACKUP_DIR);
    strcat(backup_filename, "/");
    strcat(backup_filename, filename);
    strcat(backup_filename, BACKUP_EXT);

    mkdir(BACKUP_DIR, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH); // create backup directory if it doesn't exist

    fd = open(backup_filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    file_info = (FileInfo *) malloc(sizeof(FileInfo));
    strcpy(file_info->filename, filename);
    file_info->is_backed_up = 1;

    write(fd, file_info, sizeof(FileInfo)); // write FileInfo to the backup file

    close(fd);
    free(file_info);

    print_surreal_message();
}

int main(int argc, char **argv) {
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        backup_file(argv[i]);
    }

    return 0;
}