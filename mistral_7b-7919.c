//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define FILE_NAME "data.txt"
#define BUFFER_SIZE 1024
#define FUTURISTIC_SPEED 5000

typedef struct {
    char name[50];
    int age;
    float weight;
    time_t timestamp;
} Person;

void print_person(Person person) {
    printf("%s (%d years old, %.2f kg), last modified: %s\n", person.name, person.age, person.weight, ctime(&person.timestamp));
}

Person read_person_from_file(int file_descriptor) {
    Person person;
    read(file_descriptor, &person.name, sizeof(person.name));
    read(file_descriptor, &person.age, sizeof(person.age));
    read(file_descriptor, &person.weight, sizeof(person.weight));
    read(file_descriptor, &person.timestamp, sizeof(person.timestamp));
    return person;
}

void write_person_to_file(int file_descriptor, Person person) {
    write(file_descriptor, person.name, sizeof(person.name));
    write(file_descriptor, &person.age, sizeof(person.age));
    write(file_descriptor, &person.weight, sizeof(person.weight));
    write(file_descriptor, &person.timestamp, sizeof(person.timestamp));
}

int main(int argc, char **argv) {
    int file_descriptor;
    Person person = {"John Doe", 35, 80.5, time(NULL)};

    if ((file_descriptor = open(FILE_NAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)) < 0) {
        perror("Error opening file");
        return 1;
    }

    write_person_to_file(file_descriptor, person);
    close(file_descriptor);

    if ((file_descriptor = open(FILE_NAME, O_RDONLY)) < 0) {
        perror("Error opening file for reading");
        return 1;
    }

    Person read_person = read_person_from_file(file_descriptor);
    print_person(read_person);

    close(file_descriptor);

    if (unlink(FILE_NAME) < 0) {
        perror("Error deleting file");
        return 1;
    }

    usleep(FUTURISTIC_SPEED);

    return 0;
}