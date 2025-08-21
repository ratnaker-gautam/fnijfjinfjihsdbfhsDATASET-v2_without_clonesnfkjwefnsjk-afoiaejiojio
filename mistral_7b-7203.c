//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PIPE_SIZE 100

void processData(char *data) {
    int i, len = strlen(data);
    char *holmesKeywords[] = {"poison", "murder", "theft"};

    for (i = 0; i < 3; i++) {
        if (strstr(data, holmesKeywords[i]) != NULL) {
            printf("Suspicious keyword found: %s\n", holmesKeywords[i]);
            break;
        }
    }
}

int main() {
    int fd[2], pid;
    char data[PIPE_SIZE];
    char filename[] = "input.txt";
    FILE *file;

    if (pipe(fd) == -1) {
        perror("pipe failed");
        return 1;
    }

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    } else if (pid > 0) { // Process A (Sherlock)
        close(fd[0]);
        file = fopen(filename, "r");
        if (file == NULL) {
            perror("File not found");
            return 1;
        }

        while (fgets(data, PIPE_SIZE, file) != NULL) {
            close(fd[1]);
            write(fd[1], data, strlen(data) + 1);
            wait(NULL);
            close(fd[1]);
            processData(data);
        }

        fclose(file);
        close(fd[0]);
        close(fd[1]);
    } else { // Process B (Watson)
        close(fd[1]);
        read(fd[0], data, PIPE_SIZE);
        printf("Received data from Sherlock: %s", data);
        close(fd[0]);
    }

    return 0;
}