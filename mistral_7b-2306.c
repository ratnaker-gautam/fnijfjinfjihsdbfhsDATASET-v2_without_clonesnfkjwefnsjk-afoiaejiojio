//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_NAME_LEN 256
#define BUFFER_SIZE 4096
#define ARRAY_SIZE 10
#define SEPARATOR ','

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Person;

void read_file(const char *filename, Person people[]);
int compare_names(const void *a, const void *b);
void print_person(const Person *person);
void print_array(const Person array[], int size);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Person people[ARRAY_SIZE];
    read_file(argv[1], people);

    qsort(people, ARRAY_SIZE, sizeof(Person), compare_names);

    printf("Sorted people:\n");
    print_array(people, ARRAY_SIZE);

    return EXIT_SUCCESS;
}

void read_file(const char *filename, Person people[]) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    ssize_t bytes_read;
    char line[BUFFER_SIZE];
    int index = 0;

    while ((bytes_read = read(fd, line, BUFFER_SIZE)) > 0) {
        size_t len = strlen(line);

        if (len >= sizeof(people[0].name)) {
            fprintf(stderr, "Name too long: %s\n", line);
            exit(EXIT_FAILURE);
        }

        strcpy(people[index].name, line);
        people[index++].age = atoi(strchr(line, SEPARATOR) + 1);
    }

    close(fd);
}

int compare_names(const void *a, const void *b) {
    const Person *person_a = a;
    const Person *person_b = b;

    return strcmp(person_a->name, person_b->name);
}

void print_person(const Person *person) {
    printf("%s (%d years)\n", person->name, person->age);
}

void print_array(const Person array[], int size) {
    for (int i = 0; i < size; ++i) {
        print_person(&array[i]);
    }
}