//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

#define MAX_FILE_NAME_LENGTH 100

void backup(char* source_file, char* destination_file) {
    char source_file_name[MAX_FILE_NAME_LENGTH];
    char destination_file_name[MAX_FILE_NAME_LENGTH];

    sprintf(source_file_name, "%s", source_file);
    sprintf(destination_file_name, "%s", destination_file);

    int source_fd = open(source_file_name, O_RDONLY);
    if (source_fd == -1) {
        perror("Error opening source file");
        return;
    }

    int destination_fd = open(destination_file_name, O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);
    if (destination_fd == -1) {
        perror("Error opening destination file");
        close(source_fd);
        return;
    }

    size_t bytes_read;
    char buffer[4096];
    while ((bytes_read = read(source_fd, buffer, sizeof(buffer))) > 0) {
        write(destination_fd, buffer, bytes_read);
    }

    close(source_fd);
    close(destination_fd);
}

void handle_sigint() {
    printf("Caught SIGINT, exiting...\n");
    exit(0);
}

int main() {
    signal(SIGINT, handle_sigint);

    char source_file[MAX_FILE_NAME_LENGTH];
    char destination_file[MAX_FILE_NAME_LENGTH];

    printf("Enter the source file name: ");
    fgets(source_file, sizeof(source_file), stdin);

    printf("Enter the destination file name: ");
    fgets(destination_file, sizeof(destination_file), stdin);

    backup(source_file, destination_file);

    printf("Backup completed.\n");

    return 0;
}