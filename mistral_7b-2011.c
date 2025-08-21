//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define SIZE 1024 * 1024
#define NUM_RUNS 10
#define FILENAME "benchmark_file.bin"

typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

void write_file(void) {
    FILE *fp;
    Student students[SIZE];
    int i;

    fp = fopen(FILENAME, "wb");

    for (i = 0; i < SIZE; i++) {
        strcpy(students[i].name, "Student");
        students[i].age = i;
        students[i].gpa = (float) rand() / RAND_MAX;
        fwrite(&students[i], sizeof(Student), 1, fp);
    }

    fclose(fp);
}

void read_file(void) {
    FILE *fp;
    Student student;
    int i;

    fp = fopen(FILENAME, "rb");

    for (i = 0; i < SIZE; i++) {
        fread(&student, sizeof(Student), 1, fp);
        printf("Name: %s, Age: %d, GPA: %.2f\n", student.name, student.age, student.gpa);
    }

    fclose(fp);
}

int main() {
    clock_t start, end;
    int i, j;

    srand(time(NULL));

    write_file();

    for (i = 0; i < NUM_RUNS; i++) {
        start = clock();
        read_file();
        end = clock();

        printf("Run %d completed in %.10f seconds\n", i + 1, (double)(end - start) / CLOCKS_PER_SEC);
    }

    unlink(FILENAME);

    return 0;
}