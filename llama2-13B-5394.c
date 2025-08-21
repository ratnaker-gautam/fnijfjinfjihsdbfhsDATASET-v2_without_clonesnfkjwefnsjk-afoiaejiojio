//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_NAME_LEN 256
#define MAX_AGE 100

// Declare global variables
int num_students = 0;
struct student {
    char name[MAX_NAME_LEN];
    int age;
} students[10];

void add_student(struct student *s) {
    if (num_students < 10) {
        strcpy(students[num_students].name, s->name);
        students[num_students].age = s->age;
        num_students++;
    } else {
        printf("Sorry, the class is full! You can't add more students.\n");
    }
}

void print_students() {
    printf("Here are the students in the class:\n");
    for (int i = 0; i < num_students; i++) {
        printf("Student %d: %s (%d years old)\n", i, students[i].name, students[i].age);
    }
}

int main() {
    srand(time(NULL));

    // Add some students
    struct student s1 = {"Alice", 25};
    add_student(&s1);
    struct student s2 = {"Bob", 30};
    add_student(&s2);
    struct student s3 = {"Charlie", 20};
    add_student(&s3);

    // Print the students
    print_students();

    // Add more students, but the class is full
    struct student s4 = {"David", 35};
    struct student s5 = {"Eve", 22};
    if (num_students < 10) {
        add_student(&s4);
        add_student(&s5);
    } else {
        printf("Sorry, the class is full! You can't add more students.\n");
    }

    // Print the students again
    print_students();

    return 0;
}