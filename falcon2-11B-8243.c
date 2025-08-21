//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define BUFSIZE 4096

void backup(const char *filename) {
    int fd, i;
    char buffer[BUFSIZE];
    int bytes_read = 0;
    FILE *fp;

    // Open the source file for reading
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error opening file\n");
        exit(1);
    }

    // Open the destination file for writing
    char dest_filename[FILENAME_MAX];
    sprintf(dest_filename, "%s.bak", filename);
    fp = fopen(dest_filename, "w");
    if (fp == NULL) {
        printf("Error opening backup file\n");
        exit(1);
    }

    // Read file contents into buffer
    while ((bytes_read = read(fd, buffer, BUFSIZE)) > 0) {
        fwrite(buffer, 1, bytes_read, fp);
    }

    // Close files
    fclose(fp);
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    backup(argv[1]);
    return 0;
}