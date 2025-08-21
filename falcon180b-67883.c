//Falcon-180B DATASET v1.0 Category: Educational ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_STUDENTS 100
#define MAX_NUM_COURSES 10
#define MAX_NUM_TEACHERS 20

typedef struct {
    char name[50];
    int age;
    int course_id;
    int grade;
} Student;

typedef struct {
    char name[50];
    int age;
    int course_id;
    float salary;
} Teacher;

typedef struct {
    char name[50];
    int course_id;
    int num_students;
    float avg_grade;
} Course;

int main() {

    // Initialize random seed
    srand(time(NULL));

    // Initialize students
    Student students[MAX_NUM_STUDENTS];
    int num_students = 0;

    // Initialize courses
    Course courses[MAX_NUM_COURSES];
    int num_courses = 0;

    // Initialize teachers
    Teacher teachers[MAX_NUM_TEACHERS];
    int num_teachers = 0;

    // Add students
    for (int i = 0; i < 50; i++) {
        strcpy(students[i].name, "Student ");
        sprintf(&students[i].name[10], "%d", i + 1);
        students[i].age = rand() % 30 + 18;
        students[i].course_id = rand() % 5 + 1;
        students[i].grade = rand() % 101;
        num_students++;
    }

    // Add courses
    for (int i = 0; i < 5; i++) {
        strcpy(courses[i].name, "Course ");
        sprintf(&courses[i].name[8], "%d", i + 1);
        courses[i].num_students = rand() % num_students + 1;
        courses[i].avg_grade = 0;
        num_courses++;
    }

    // Add teachers
    for (int i = 0; i < 10; i++) {
        strcpy(teachers[i].name, "Teacher ");
        sprintf(&teachers[i].name[9], "%d", i + 1);
        teachers[i].age = rand() % 50 + 25;
        teachers[i].course_id = rand() % num_courses + 1;
        teachers[i].salary = rand() % 5000 + 2000;
        num_teachers++;
    }

    // Print students
    printf("\nStudents:\n");
    for (int i = 0; i < num_students; i++) {
        printf("Name: %s\nAge: %d\nCourse ID: %d\nGrade: %d\n\n", students[i].name, students[i].age, students[i].course_id, students[i].grade);
    }

    // Print courses
    printf("\nCourses:\n");
    for (int i = 0; i < num_courses; i++) {
        printf("Name: %s\nNumber of Students: %d\nAverage Grade: %.2f\n\n", courses[i].name, courses[i].num_students, courses[i].avg_grade);
    }

    // Print teachers
    printf("\nTeachers:\n");
    for (int i = 0; i < num_teachers; i++) {
        printf("Name: %s\nAge: %d\nCourse ID: %d\nSalary: $%.2f\n\n", teachers[i].name, teachers[i].age, teachers[i].course_id, teachers[i].salary);
    }

    return 0;

}