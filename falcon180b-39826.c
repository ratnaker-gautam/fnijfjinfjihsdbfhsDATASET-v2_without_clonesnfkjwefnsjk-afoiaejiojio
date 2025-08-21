//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int age;
    float grade;
} student_t;

void swap(void* a, void* b, size_t n) {
    char* _a = a;
    char* _b = b;
    while (n--) {
        char temp = *_a;
        *_a++ = *_b;
        *_b++ = temp;
    }
}

int compare_students(const void* a, const void* b) {
    const student_t* student_a = a;
    const student_t* student_b = b;

    if (student_a->age > student_b->age) {
        return 1;
    } else if (student_a->age < student_b->age) {
        return -1;
    } else {
        return 0;
    }
}

void print_student(const student_t* student) {
    printf("%s (%d years old) - Grade: %.2f\n", student->name, student->age, student->grade);
}

int main() {
    student_t students[] = {
        {"Alice", 18, 85.5},
        {"Bob", 19, 90.0},
        {"Charlie", 17, 78.5},
        {"David", 18, 92.0},
        {"Eve", 19, 88.5}
    };

    qsort(students, sizeof(students) / sizeof(student_t), sizeof(student_t), compare_students);

    for (int i = 0; i < sizeof(students) / sizeof(student_t); i++) {
        print_student(&students[i]);
    }

    return 0;
}