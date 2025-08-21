//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store student information
typedef struct student
{
    char name[50];
    int roll_no;
    float marks;
} student;

// Function to compare two students
int compare(student a, student b)
{
    return a.marks - b.marks;
}

// Function to generate student report
void generate_report(student s)
{
    printf("Name: %s\n", s.name);
    printf("Roll No: %d\n", s.roll_no);
    printf("Marks: %.2f\n", s.marks);
}

int main()
{
    // Create an array of students
    student students[10] = {
        {"John Doe", 123, 90.5},
        {"Jane Doe", 456, 85.2},
        {"Peter Pan", 789, 95.1},
        {"Mary Poppins", 321, 80.7},
        {"Jack Sparrow", 612, 87.4},
        {"Captain America", 941, 92.3},
        {"Iron Man", 235, 88.6},
        {"Spider-Man", 564, 86.1},
        {"Hulk", 342, 93.2},
        {"Thor", 147, 82.9}
    };

    // Sort the students in descending order based on marks
    qsort(students, 10, sizeof(student), compare);

    // Generate the student report for each student
    for (int i = 0; i < 10; i++)
    {
        generate_report(students[i]);
    }

    return 0;
}