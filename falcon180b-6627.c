//Falcon-180B DATASET v1.0 Category: Educational ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_GRADE_COUNT 10

typedef struct {
    char name[MAX_NAME_LEN];
    int grades[MAX_GRADE_COUNT];
    int num_grades;
} Student;

void read_student(Student* student) {
    printf("Enter student name: ");
    scanf("%s", student->name);

    printf("Enter number of grades: ");
    scanf("%d", &student->num_grades);

    for (int i = 0; i < student->num_grades; i++) {
        printf("Enter grade %d: ", i + 1);
        scanf("%d", &student->grades[i]);
    }
}

void print_student(const Student* student) {
    printf("Name: %s\n", student->name);
    printf("Grades:\n");
    for (int i = 0; i < student->num_grades; i++) {
        printf("%d ", student->grades[i]);
    }
    printf("\n");
}

int main() {
    int num_students;

    printf("Enter number of students: ");
    scanf("%d", &num_students);

    Student students[num_students];

    for (int i = 0; i < num_students; i++) {
        read_student(&students[i]);
    }

    printf("Students:\n");
    for (int i = 0; i < num_students; i++) {
        print_student(&students[i]);
    }

    return 0;
}