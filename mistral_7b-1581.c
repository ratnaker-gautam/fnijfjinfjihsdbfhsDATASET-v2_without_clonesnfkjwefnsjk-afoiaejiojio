//MISTRAL-7B DATASET v1.0 Category: Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

typedef struct {
    char name[100];
    int age;
    float height;
    char favorite_color[20];
} Person;

void print_person(Person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Height: %.2f\n", person.height);
    printf("Favorite Color: %s\n", person.favorite_color);
    printf("\n");
}

Person create_person(char *name, int age, float height, char *color) {
    Person new_person;
    strcpy(new_person.name, name);
    new_person.age = age;
    new_person.height = height;
    strcpy(new_person.favorite_color, color);
    return new_person;
}

int main() {
    int fd;
    char filename[] = "people.dat";
    Person john = create_person("John Doe", 30, 1.85, "Blue");
    Person jane = create_person("Jane Doe", 25, 1.68, "Red");

    fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    write(fd, &john, sizeof(Person));
    write(fd, &jane, sizeof(Person));

    close(fd);

    printf("Data written to file successfully!\n");

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file for reading");
        exit(EXIT_FAILURE);
    }

    Person read_john, read_jane;
    read(fd, &read_john, sizeof(Person));
    read(fd, &read_jane, sizeof(Person));

    close(fd);

    printf("Read person john:\n");
    print_person(read_john);
    printf("Read person jane:\n");
    print_person(read_jane);

    return EXIT_SUCCESS;
}