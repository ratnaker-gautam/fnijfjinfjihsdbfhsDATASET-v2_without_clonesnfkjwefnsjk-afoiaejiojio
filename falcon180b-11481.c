//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define TRUE 1
#define FALSE 0

typedef struct {
    int id;
    char name[20];
    int age;
} Person;

int main() {
    int fd[2];
    pid_t child_pid;
    Person person;

    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed");
        exit(EXIT_FAILURE);
    }

    child_pid = fork();

    if (child_pid < 0) {
        fprintf(stderr, "Fork Failed");
        exit(EXIT_FAILURE);
    } else if (child_pid > 0) {
        close(fd[0]);
        write(fd[1], &person, sizeof(Person));
        close(fd[1]);
        wait(NULL);
    } else {
        close(fd[1]);
        read(fd[0], &person, sizeof(Person));
        close(fd[0]);

        printf("ID: %d\n", person.id);
        printf("Name: %s\n", person.name);
        printf("Age: %d\n", person.age);

        exit(EXIT_SUCCESS);
    }

    return 0;
}