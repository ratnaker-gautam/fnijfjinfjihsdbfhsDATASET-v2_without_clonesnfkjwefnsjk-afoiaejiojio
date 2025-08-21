//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{

    // Student Information
    char name[20];
    int roll_no;
    float marks;

    // Exam Information
    int exam_id;
    char subject[50];
    int marks_obtained;

    // Database Operations
    FILE *fp;
    fp = fopen("exam_data.txt", "a");

    // Get Student Information
    printf("Enter your name: ");
    scanf("%s", name);

    printf("Enter your roll number: ");
    scanf("%d", &roll_no);

    printf("Enter your marks: ");
    scanf("%f", &marks);

    // Get Exam Information
    printf("Enter the exam ID: ");
    scanf("%d", &exam_id);

    printf("Enter the subject: ");
    scanf("%s", subject);

    printf("Enter the marks obtained: ");
    scanf("%d", &marks_obtained);

    // Store Data in Database
    fprintf(fp, "%s, %d, %.2f, %d, %s, %d\n", name, roll_no, marks, exam_id, subject, marks_obtained);

    // Close Database File
    fclose(fp);

    // Display Confirmation Message
    printf("Data stored successfully!");

    return 0;
}