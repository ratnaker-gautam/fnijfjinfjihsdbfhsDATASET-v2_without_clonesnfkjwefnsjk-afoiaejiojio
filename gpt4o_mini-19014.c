//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_COURSES 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float grades[MAX_COURSES];
    int num_courses;
} Student;

typedef struct {
    char course_name[NAME_LENGTH];
    int course_code;
} Course;

// Function to initialize a student
void initialize_student(Student *student, const char *name) {
    strncpy(student->name, name, NAME_LENGTH);
    student->num_courses = 0;
    memset(student->grades, 0, sizeof(student->grades));
}

// Function to apply a grade to a student for a specific course
void assign_grade(Student *student, float grade, int course_index) {
    if (course_index < MAX_COURSES && course_index >= 0) {
        student->grades[course_index] = grade;
        if (course_index + 1 > student->num_courses) {
            student->num_courses = course_index + 1;
        }
    } else {
        printf("Invalid course index!\n");
    }
}

// Function to calculate the average grade for a student
float calculate_average(Student *student) {
    if (student->num_courses == 0) return 0.0;
    float sum = 0.0;
    for (int i = 0; i < student->num_courses; i++) {
        sum += student->grades[i];
    }
    return sum / student->num_courses;
}

// Function to print student information
void print_student_info(Student *student) {
    printf("Student Name: %s\n", student->name);
    printf("Grades: ");
    for (int i = 0; i < student->num_courses; i++) {
        printf("%.2f ", student->grades[i]);
    }
    printf("\nAverage Grade: %.2f\n", calculate_average(student));
}

// Function to add a course
void add_course(Course *courses, int *num_courses, const char *course_name, int course_code) {
    if (*num_courses < MAX_COURSES) {
        strncpy(courses[*num_courses].course_name, course_name, NAME_LENGTH);
        courses[*num_courses].course_code = course_code;
        (*num_courses)++;
    } else {
        printf("Course limit reached!\n");
    }
}

// Function to print all courses
void print_courses(Course *courses, int num_courses) {
    printf("Courses Offered:\n");
    for (int i = 0; i < num_courses; i++) {
        printf("Code: %d, Name: %s\n", courses[i].course_code, courses[i].course_name);
    }
}

// Main function
int main() {
    Student students[MAX_STUDENTS];
    Course courses[MAX_COURSES];
    int num_students = 0;
    int num_courses = 0;

    // Adding some sample courses
    add_course(courses, &num_courses, "Mathematics", 101);
    add_course(courses, &num_courses, "Physics", 102);
    add_course(courses, &num_courses, "Chemistry", 103);
    add_course(courses, &num_courses, "Biology", 104);

    // Print available courses
    print_courses(courses, num_courses);

    // Initialize some students
    initialize_student(&students[num_students++], "Alice");
    initialize_student(&students[num_students++], "Bob");
    
    // Assign grades
    assign_grade(&students[0], 90.5, 0); // Alice for Mathematics
    assign_grade(&students[0], 85.0, 1); // Alice for Physics
    assign_grade(&students[1], 78.0, 2); // Bob for Chemistry
    assign_grade(&students[1], 88.5, 0); // Bob for Mathematics

    // Print student information
    for (int i = 0; i < num_students; i++) {
        print_student_info(&students[i]);
        printf("\n");
    }

    return 0;
}