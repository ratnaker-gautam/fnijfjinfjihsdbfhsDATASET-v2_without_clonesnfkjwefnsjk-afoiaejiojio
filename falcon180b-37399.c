//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1024

//Struct for storing data
typedef struct {
    char name[20];
    int age;
} Person;

//Function to send data
void sendData(int fd, Person* person) {
    int n = write(fd, person, sizeof(Person));
    if (n!= sizeof(Person)) {
        printf("Error in writing data\n");
        exit(1);
    }
}

//Function to receive data
void receiveData(int fd, Person* person) {
    int n = read(fd, person, sizeof(Person));
    if (n!= sizeof(Person)) {
        printf("Error in reading data\n");
        exit(1);
    }
}

//Function to display data
void displayData(Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
}

int main() {
    int fd[2];
    pid_t pid;

    //Creating pipe
    if (pipe(fd) == -1) {
        printf("Error in creating pipe\n");
        exit(1);
    }

    //Creating child process
    pid = fork();

    if (pid == 0) {
        //Child process
        Person person = {"John", 25};
        sendData(fd[1], &person);
        close(fd[0]);
        close(fd[1]);
        exit(0);
    } else if (pid > 0) {
        //Parent process
        Person person;
        receiveData(fd[0], &person);
        displayData(&person);
        close(fd[0]);
        close(fd[1]);
    } else {
        //Error in creating child process
        printf("Error in creating child process\n");
        exit(1);
    }

    return 0;
}