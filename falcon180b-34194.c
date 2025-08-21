//Falcon-180B DATASET v1.0 Category: System administration ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

void create_file(char *filename) {
    int fd = open(filename, O_CREAT | O_WRONLY, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("Error creating file");
        exit(1);
    }
    close(fd);
}

void read_file(char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        exit(1);
    }
    char buffer[100];
    read(fd, buffer, sizeof(buffer));
    close(fd);
    printf("File contents: %s\n", buffer);
}

void write_to_file(char *filename) {
    int fd = open(filename, O_WRONLY | O_APPEND);
    if (fd == -1) {
        perror("Error opening file");
        exit(1);
    }
    char buffer[100] = "Hello, world!";
    write(fd, buffer, strlen(buffer));
    close(fd);
}

int main() {
    pid_t pid;
    int status;

    create_file("example.txt");
    read_file("example.txt");
    write_to_file("example.txt");

    pid = fork();
    if (pid == 0) {
        execlp("ls", "ls", "-l", NULL);
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}