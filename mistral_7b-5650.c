//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/types.h>

#define MAX_FILE_SIZE 1024*1024 // 1MB
#define BUFFER_SIZE 1024
#define BACKUP_DIR "/tmp/backup/"
#define BACKUP_EXT ".bak"

int create_backup_file(const char *filename){
    int fd_new, fd_old;
    char new_filename[128];
    struct stat file_stat;

    if(stat(filename, &file_stat) < 0){
        perror("Error getting file size");
        return -1;
    }

    if(file_stat.st_size > MAX_FILE_SIZE){
        fprintf(stderr, "File too big to backup (%ld bytes)\n", file_stat.st_size);
        return -1;
    }

    snprintf(new_filename, sizeof(new_filename), "%s%s%s", BACKUP_DIR, filename, BACKUP_EXT);

    fd_old = open(filename, O_RDONLY);
    fd_new = open(new_filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if(fd_old < 0 || fd_new < 0){
        perror("Error opening files");
        if(fd_new >= 0) close(fd_new);
        if(fd_old >= 0) close(fd_old);
        return -1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    while((bytes_read = read(fd_old, buffer, BUFFER_SIZE)) > 0){
        write(fd_new, buffer, bytes_read);
    }

    close(fd_new);
    close(fd_old);

    return 0;
}

void backup_file(const char *filename){
    if(create_backup_file(filename) < 0){
        fprintf(stderr, "Error creating backup of %s\n", filename);
    } else {
        printf("Backed up %s to %s%s\n", filename, BACKUP_DIR, BACKUP_EXT);
    }
}

int main(int argc, char **argv){
    if(argc < 2){
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    backup_file(argv[1]);

    return 0;
}