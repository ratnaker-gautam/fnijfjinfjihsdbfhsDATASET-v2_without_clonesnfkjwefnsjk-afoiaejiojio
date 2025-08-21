//Falcon-180B DATASET v1.0 Category: System administration ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

int main() {
    int fd[2];
    pid_t pid;
    char input_buffer[MAX_LINE_SIZE];
    char *line = NULL;
    size_t line_size = 0;
    ssize_t read_bytes;

    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed\n");
        return 1;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Fork failed\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        close(fd[0]); // Close reading end
        dup2(fd[1], STDOUT_FILENO); // Redirect stdout to write end
        close(fd[1]); // Close writing end
        execlp("ls", "ls", NULL);
        perror("execlp");
        return 1;
    } else {
        // Parent process
        close(fd[1]); // Close writing end
        while ((read_bytes = read(fd[0], input_buffer, MAX_LINE_SIZE))!= 0) {
            if (read_bytes == -1) {
                fprintf(stderr, "Read failed\n");
                return 1;
            }
            input_buffer[read_bytes] = '\0';
            line = realloc(line, line_size + read_bytes + 1);
            if (line == NULL) {
                fprintf(stderr, "Realloc failed\n");
                return 1;
            }
            strcat(line, input_buffer);
            line_size += read_bytes;
        }
        close(fd[0]); // Close reading end
        printf("%s", line);
        free(line);
    }

    return 0;
}