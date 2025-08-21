//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char *name;
    int id;
    float grade;
} Student;

typedef struct {
    char *name;
    int num_students;
    Student students[MAX_ROWS];
} Course;

Course courses[MAX_COLS];

void add_course(char *name) {
    int i;
    for (i = 0; i < MAX_COLS; i++) {
        if (courses[i].name == NULL) {
            courses[i].name = name;
            courses[i].num_students = 0;
            break;
        }
    }
}

void add_student(char *course_name, char *name, int id, float grade) {
    int i;
    for (i = 0; i < MAX_COLS; i++) {
        if (courses[i].name!= NULL && strcmp(courses[i].name, course_name) == 0) {
            courses[i].students[courses[i].num_students++] = (Student) {
               .name = name,
               .id = id,
               .grade = grade
            };
            break;
        }
    }
}

void print_courses() {
    int i, j;
    for (i = 0; i < MAX_COLS; i++) {
        if (courses[i].name!= NULL) {
            printf("%s:\n", courses[i].name);
            for (j = 0; j < courses[i].num_students; j++) {
                printf("  %s (%d) - Grade: %.2f\n", courses[i].students[j].name, courses[i].students[j].id, courses[i].students[j].grade);
            }
        }
    }
}

int main() {
    add_course("Math");
    add_course("Physics");
    add_course("Chemistry");

    add_student("Math", "Alice", 1, 90.5);
    add_student("Math", "Bob", 2, 85.3);
    add_student("Physics", "Charlie", 3, 92.7);
    add_student("Chemistry", "David", 4, 78.9);

    print_courses();

    return 0;
}