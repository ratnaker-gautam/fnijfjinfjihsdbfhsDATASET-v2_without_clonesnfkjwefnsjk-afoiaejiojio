//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_THEORY_LENGTH 1024
#define NUM_THEORIES 5

const char *theories[] = {
    "The moon landing was faked by the government.\n",
    "The Illuminati controls the world's finances.\n",
    "The U.S. government invented AIDS as a biological weapon.\n",
    "Reptilians live among us and control world leaders.\n",
    "The pyramids were built by extraterrestrials.\n"
};

int main() {
    pid_t child_pid;
    int fd[2];
    char theory[MAX_THEORY_LENGTH];

    // Create pipe for inter-process communication
    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    child_pid = fork();

    if (child_pid == -1) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    // Parent process selects a random theory and writes it to the pipe
    if (getpid() > 0) {
        int index = rand() % NUM_THEORIES;
        strcpy(theory, theories[index]);
        write(fd[1], theory, strlen(theory));
        close(fd[0]);
        close(fd[1]);
        exit(EXIT_SUCCESS);
    }

    // Child process reads the theory from the pipe and prints it
    close(fd[1]);
    read(fd[0], theory, MAX_THEORY_LENGTH);
    printf("Conspiracy theory: %s", theory);
    close(fd[0]);
    exit(EXIT_SUCCESS);
}