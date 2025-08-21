//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

// Function to read log file
int read_log_file(const char* filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening log file");
        exit(1);
    }

    char buffer[1024];
    int bytes_read = 0;
    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        printf("%s", buffer);
    }

    close(fd);
    return 0;
}

// Function to analyze log file
void analyze_log_file(const char* filename) {
    char line[256];
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening log file");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (strstr(word, "error")!= NULL || strstr(word, "exception")!= NULL) {
                printf("Error: %s\n", word);
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);
}

// Function to handle child process
void handle_child_process(int status) {
    if (WIFEXITED(status)) {
        printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Child process terminated by signal %d\n", WTERMSIG(status));
    } else {
        printf("Child process terminated abnormally\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s log_file\n", argv[0]);
        return 1;
    }

    int status;
    pid_t pid = fork();
    if (pid < 0) {
        perror("Error creating child process");
        exit(1);
    } else if (pid == 0) {
        // Child process
        read_log_file(argv[1]);
        exit(0);
    } else {
        // Parent process
        waitpid(pid, &status, 0);
        handle_child_process(status);
        analyze_log_file(argv[1]);
    }

    return 0;
}