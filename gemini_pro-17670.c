//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int id;
    char name[50];
    int marks;
} Student;

Student students[100];
int num_students = 0;

void add_student(int id, char *name, int marks)
{
    if (num_students >= 100)
    {
        printf("Error: Maximum number of students reached.\n");
        return;
    }

    students[num_students].id = id;
    strcpy(students[num_students].name, name);
    students[num_students].marks = marks;
    num_students++;
}

void print_students()
{
    for (int i = 0; i < num_students; i++)
    {
        printf("Student %d: %s (%d marks)\n", students[i].id, students[i].name, students[i].marks);
    }
}

void sort_students_by_marks(Student *students, int num_students)
{
    for (int i = 0; i < num_students - 1; i++)
    {
        for (int j = 0; j < num_students - i - 1; j++)
        {
            if (students[j].marks < students[j + 1].marks)
            {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

int main()
{
    // Add some students
    add_student(1, "John Doe", 90);
    add_student(2, "Jane Doe", 85);
    add_student(3, "Peter Parker", 95);
    add_student(4, "Mary Jane Watson", 88);
    add_student(5, "Harry Potter", 100);

    // Print the students
    printf("Students:\n");
    print_students();

    // Sort the students by marks
    sort_students_by_marks(students, num_students);

    // Print the sorted students
    printf("\nSorted students by marks:\n");
    print_students();

    return 0;
}