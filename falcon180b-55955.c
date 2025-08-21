//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 4096

void backup_file(const char* source_file, const char* destination_file) {
    int source_fd = open(source_file, O_RDONLY);
    int dest_fd = open(destination_file, O_WRONLY | O_CREAT, 0644);

    if (source_fd == -1 || dest_fd == -1) {
        printf("Error opening file.\n");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(source_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(dest_fd, buffer, bytes_read)!= bytes_read) {
            printf("Error writing to file.\n");
            exit(1);
        }
    }

    close(source_fd);
    close(dest_fd);
}

int main(int argc, char** argv) {
    if (argc!= 4) {
        printf("Usage: %s <source_file> <destination_file> <log_file>\n", argv[0]);
        exit(1);
    }

    const char* source_file = argv[1];
    const char* destination_file = argv[2];
    const char* log_file = argv[3];

    backup_file(source_file, destination_file);

    FILE* log_fd = fopen(log_file, "a");
    if (log_fd == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    fprintf(log_fd, "Backup of %s to %s completed.\n", source_file, destination_file);
    fclose(log_fd);

    return 0;
}