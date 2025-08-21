//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_FILE_SIZE 1024 * 1024

void child_process(int source_fd, int dest_fd) {
    char buffer[MAX_FILE_SIZE];
    int bytes_read = read(source_fd, buffer, sizeof(buffer));
    while (bytes_read > 0) {
        write(dest_fd, buffer, bytes_read);
        bytes_read = read(source_fd, buffer, sizeof(buffer));
    }
    close(source_fd);
    close(dest_fd);
}

int main() {
    pid_t child_pid;
    int source_fd, dest_fd;
    char source_file[] = "source.txt";
    char dest_file[] = "destination.txt";

    if ((source_fd = open(source_file, O_RDONLY)) == -1) {
        perror("Error opening source file");
        return 1;
    }

    if ((dest_fd = open(dest_file, O_WRONLY | O_CREAT, S_IRUSR | S_IWUSR)) == -1) {
        perror("Error creating destination file");
        return 1;
    }

    if ((child_pid = fork()) == -1) {
        perror("Error creating child process");
        return 1;
    } else if (child_pid == 0) {
        close(source_fd);
        close(dest_fd);
        child_process(source_fd, dest_fd);
        return 0;
    } else {
        close(dest_fd);
        waitpid(child_pid, NULL, 0);
        if (unlink(dest_file) == -1) {
            perror("Error deleting destination file");
            return 1;
        }
        close(source_fd);
    }

    return 0;
}