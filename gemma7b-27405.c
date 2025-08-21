//Gemma-7B DATASET v1.0 Category: Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store information about a student
typedef struct Student
{
    char name[20];
    int rollno;
    float marks;
} Student;

// Function to compare two students
int compareStudents(Student *a, Student *b)
{
    return strcmp(a->name, b->name);
}

// Function to find the student with the highest marks
Student *findHighestMarks(Student *students, int numStudents)
{
    Student *highestMarksStudent = students;
    for (int i = 0; i < numStudents; i++)
    {
        if (highestMarksStudent->marks < students[i].marks)
        {
            highestMarksStudent = &students[i];
        }
    }
    return highestMarksStudent;
}

int main()
{
    // Create an array of students
    Student students[3] =
    {
        {"John Doe", 1234, 90.5},
        {"Jane Doe", 5678, 85.2},
        {"Peter Pan", 9841, 70.1}
    };

    // Find the student with the highest marks
    Student *highestMarksStudent = findHighestMarks(students, 3);

    // Print the student with the highest marks
    printf("The student with the highest marks is: %s", highestMarksStudent->name);

    return 0;
}