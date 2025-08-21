//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100000

typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

void print_students(Student students[]) {
    for (int i = 0; i < SIZE; i++) {
        printf("%s (%d years old) has a GPA of %.2f\n", students[i].name, students[i].age, students[i].gpa);
    }
}

int main() {
    srand(time(NULL));

    Student students[SIZE];

    printf("Generating %d random students...\n", SIZE);
    clock_t start = clock();

    for (int i = 0; i < SIZE; i++) {
        strcpy(students[i].name, "Student");
        students[i].age = rand() % 100;
        students[i].gpa = ((float) rand() / RAND_MAX) * 4.0;
    }

    clock_t end = clock();
    double generate_time = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Generated %d students in %.2fs\n", SIZE, generate_time);

    printf("Printing students' information...\n");
    start = clock();
    print_students(students);
    end = clock();
    double print_time = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Printed %d students' information in %.2fs\n", SIZE, print_time);

    printf("\nBenchmark results:\n");
    printf("1. Generating %d random students took %.2fs\n", SIZE, generate_time);
    printf("2. Printing students' information took %.2fs\n", print_time);

    return 0;
}