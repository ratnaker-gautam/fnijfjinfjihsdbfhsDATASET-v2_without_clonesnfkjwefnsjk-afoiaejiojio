//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[20];
    int age;
} Person;

int main() {
    int fd[2];
    pid_t pid;
    Person person;

    if (pipe(fd) == -1) {
        printf("Pipe failed\n");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        printf("Fork Failed\n");
        exit(1);
    } else if (pid == 0) {
        close(fd[0]);
        read(fd[1], &person, sizeof(Person));
        printf("Child received: ");
        printf("ID: %d\n", person.id);
        printf("Name: %s\n", person.name);
        printf("Age: %d\n", person.age);
        close(fd[1]);
        exit(0);
    } else {
        close(fd[1]);
        person.id = 1;
        strcpy(person.name, "John");
        person.age = 25;
        write(fd[0], &person, sizeof(Person));
        close(fd[0]);
        wait(NULL);
    }

    return 0;
}