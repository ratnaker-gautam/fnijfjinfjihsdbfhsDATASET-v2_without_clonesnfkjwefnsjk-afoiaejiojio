//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 1024
#define TRUE 1
#define FALSE 0

typedef struct {
    char name[MAX_SIZE];
    int age;
} Person;

int main() {
    int fd[2];
    pid_t child_pid;
    Person person;
    char buffer[MAX_SIZE];

    // create pipe
    if (pipe(fd) == -1) {
        printf("Pipe failed\n");
        exit(1);
    }

    // fork child process
    child_pid = fork();

    if (child_pid == -1) {
        printf("Fork failed\n");
        exit(1);
    } else if (child_pid == 0) {
        // child process writes to pipe
        snprintf(person.name, MAX_SIZE, "John");
        person.age = 25;
        write(fd[1], &person, sizeof(Person));
        close(fd[1]);
        exit(0);
    } else {
        // parent process reads from pipe
        close(fd[0]);
        read(fd[1], &person, sizeof(Person));
        close(fd[1]);
        printf("Name: %s, Age: %d\n", person.name, person.age);
    }

    return 0;
}