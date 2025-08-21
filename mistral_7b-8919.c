//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 1000000

typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

void strcpy_custom(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

Student* create_students() {
    Student* students = (Student*) calloc(N, sizeof(Student));
    if (!students) {
        fprintf(stderr, "Failed to allocate memory for %d students.\n", N);
        exit(EXIT_FAILURE);
    }

    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        strcpy_custom(students[i].name, "Student");
        students[i].age = rand() % 100;
        students[i].gpa = (float) rand() / RAND_MAX;
    }

    return students;
}

void print_students(Student* students) {
    for (int i = 0; i < N; i++) {
        printf("Student %d: %s, %d years old, GPA: %.2f\n", i + 1, students[i].name, students[i].age, students[i].gpa);
    }
}

int main() {
    Student* students = create_students();
    print_students(students);
    free(students);

    return EXIT_SUCCESS;
}