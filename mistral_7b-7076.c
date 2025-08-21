//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_BUFFER_SIZE 1024
#define NUM_OF_ITERATIONS 100000
#define FILENAME "benchmark.txt"

typedef struct {
    char name[50];
    int age;
    float height;
    char favorite_color[20];
} Person;

void create_file() {
    int fd = open(FILENAME, O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd < 0) {
        perror("Error opening file.");
        exit(EXIT_FAILURE);
    }

    char message[100] = "Welcome to the benchmarking program!";
    write(fd, message, strlen(message));
    close(fd);
}

void write_to_file(Person person) {
    int fd = open(FILENAME, O_WRONLY, 0644);
    if (fd < 0) {
        perror("Error opening file.");
        exit(EXIT_FAILURE);
    }

    char person_data[MAX_BUFFER_SIZE];
    sprintf(person_data, "%s:%d:%.2f:%s\n", person.name, person.age, person.height, person.favorite_color);
    write(fd, person_data, strlen(person_data));
    close(fd);
}

void read_from_file() {
    int fd = open(FILENAME, O_RDONLY, 0644);
    if (fd < 0) {
        perror("Error opening file.");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, MAX_BUFFER_SIZE);

    ssize_t n = read(fd, buffer, MAX_BUFFER_SIZE - 1);
    if (n < 0) {
        perror("Error reading from file.");
        exit(EXIT_FAILURE);
    }

    printf("File contents:\n%s\n", buffer);
    close(fd);
}

void populate_persons_array(Person array[], int size) {
    for (int i = 0; i < size; i++) {
        strcpy(array[i].name, "Person");
        array[i].age = i + 1;
        array[i].height = (float) (i + 1) * 0.01;
        strcpy(array[i].favorite_color, "Red");
    }
}

void benchmark_write_function() {
    Person persons[NUM_OF_ITERATIONS];
    populate_persons_array(persons, NUM_OF_ITERATIONS);

    clock_t start = clock();
    for (int i = 0; i < NUM_OF_ITERATIONS; i++) {
        write_to_file(persons[i]);
    }
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken to write to file: %.10f seconds\n", time_taken);
}

void benchmark_read_function() {
    Person persons[NUM_OF_ITERATIONS];
    populate_persons_array(persons, NUM_OF_ITERATIONS);

    clock_t start = clock();
    for (int i = 0; i < NUM_OF_ITERATIONS; i++) {
        read_from_file();
    }
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken to read from file: %.10f seconds\n", time_taken);
}

int main() {
    create_file();

    printf("Performing write benchmark...\n");
    benchmark_write_function();
    printf("\n");

    printf("Performing read benchmark...\n");
    benchmark_read_function();
    printf("\n");

    return 0;
}