//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 25
#define MAX_AGE 100
#define MAX_GPA 4.0

int main() {
    // Define a struct to store student information
    struct student {
        char name[MAX_NAME_LENGTH];
        int age;
        double gpa;
    };

    // Create an array of structs to store student information
    struct student students[5];

    // Define a function to read student information from the user
    void read_student_info(struct student *student) {
        printf("Enter your name: ");
        fgets(student->name, MAX_NAME_LENGTH, stdin);
        printf("Enter your age: ");
        scanf("%d", &student->age);
        printf("Enter your GPA: ");
        scanf("%lf", &student->gpa);
    }

    // Define a function to print student information in a creative way
    void print_student_info(struct student *student) {
        printf("Hear ye, hear ye! Behold the brilliant mind of %s, aged %d, with a GPA of %lf!\n", student->name, student->age, student->gpa);
        printf("This %s is a %s student, with a %s GPA, and a passion for %s.\n", student->name, student->age < 25 ? "young" : "mature", student->gpa > 3.5 ? "distinguished" : "commendable", student->name[0] == 'A' ? "astronomy" : "art history");
    }

    // Initialize the array of structs with default values
    for (int i = 0; i < 5; i++) {
        students[i].name[0] = '\0';
        students[i].age = 0;
        students[i].gpa = 0.0;
    }

    // Read student information from the user and store it in the array
    for (int i = 0; i < 5; i++) {
        read_student_info(&students[i]);
    }

    // Print the student information in a creative way
    for (int i = 0; i < 5; i++) {
        print_student_info(&students[i]);
    }

    return 0;
}