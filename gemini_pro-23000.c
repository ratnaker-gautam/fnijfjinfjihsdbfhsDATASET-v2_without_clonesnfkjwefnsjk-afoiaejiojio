//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store student data
typedef struct student
{
    char name[30];
    char roll[10];
    int marks[5];
    float average;
} student;

// Function to generate random marks
void generate_marks(student *s)
{
    for (int i = 0; i < 5; i++)
    {
        s->marks[i] = rand() % 100;
    }
}

// Function to calculate average marks
void calculate_average(student *s)
{
    s->average = 0;
    for (int i = 0; i < 5; i++)
    {
        s->average += s->marks[i];
    }
    s->average /= 5;
}

// Function to print student data
void print_student(student s)
{
    printf("Name: %s\n", s.name);
    printf("Roll: %s\n", s.roll);
    printf("Marks: ");
    for (int i = 0; i < 5; i++)
    {
        printf("%d ", s.marks[i]);
    }
    printf("\nAverage: %.2f\n", s.average);
}

// Main function
int main()
{
    // Initialize random number generator
    srand(time(NULL));

    // Create an array of students
    student students[10];

    // Generate random marks for each student
    for (int i = 0; i < 10; i++)
    {
        generate_marks(&students[i]);
    }

    // Calculate average marks for each student
    for (int i = 0; i < 10; i++)
    {
        calculate_average(&students[i]);
    }

    // Print student data
    for (int i = 0; i < 10; i++)
    {
        print_student(students[i]);
    }

    return 0;
}