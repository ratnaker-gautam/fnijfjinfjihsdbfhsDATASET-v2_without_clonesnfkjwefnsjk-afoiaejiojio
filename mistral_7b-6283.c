//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define FILE_NAME "happy.txt"

typedef struct {
    char name[20];
    int age;
    float height;
} Person;

void write_happy_file(const char *message) {
    int fd = open(FILE_NAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    size_t message_len = strlen(message);
    if (write(fd, message, message_len) != message_len) {
        perror("Error writing to file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Written '%s' to %s\n", message, FILE_NAME);
    close(fd);
}

Person read_person_from_file() {
    int fd = open(FILE_NAME, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    Person person;
    if (read(fd, &person, sizeof(Person)) != sizeof(Person)) {
        perror("Error reading from file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Person read from file: name=%s, age=%d, height=%.2f\n", person.name, person.age, person.height);
    close(fd);
    return person;
}

void write_person_to_file(const Person *person) {
    int fd = open(FILE_NAME, O_WRONLY | O_TRUNC);
    if (fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    if (write(fd, person, sizeof(Person)) != sizeof(Person)) {
        perror("Error writing to file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Person written to file: name=%s, age=%d, height=%.2f\n", person->name, person->age, person->height);
    close(fd);
}

int main() {
    printf("Hello, let's create a happy file and write some data to it!\n");

    write_happy_file("Life is beautiful!");

    Person happy_person = {"John Doe", 30, 1.75};
    printf("Let's write a happy person to the file:\n");
    printf("name=%s, age=%d, height=%.2f\n", happy_person.name, happy_person.age, happy_person.height);
    write_person_to_file(&happy_person);

    printf("\nLet's read the person back from the file:\n");
    Person read_person = read_person_from_file();

    return 0;
}