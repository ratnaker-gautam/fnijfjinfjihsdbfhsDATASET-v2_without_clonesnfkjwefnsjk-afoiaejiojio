//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store student data
typedef struct student {
    char name[50];
    int roll_no;
    char course[50];
    int marks;
} student;

// Function to read student data from a file
void read_students(student *students, int n) {
    FILE *fp;
    fp = fopen("students.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        fscanf(fp, "%s %d %s %d", students[i].name, &students[i].roll_no, students[i].course, &students[i].marks);
    }
    fclose(fp);
}

// Function to write student data to a file
void write_students(student *students, int n) {
    FILE *fp;
    fp = fopen("students.txt", "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s %d %s %d\n", students[i].name, students[i].roll_no, students[i].course, students[i].marks);
    }
    fclose(fp);
}

// Function to display student data
void display_students(student *students, int n) {
    printf("Students:\n");
    for (int i = 0; i < n; i++) {
        printf("%s %d %s %d\n", students[i].name, students[i].roll_no, students[i].course, students[i].marks);
    }
}

// Function to search student by roll number
student *search_student(student *students, int n, int roll_no) {
    for (int i = 0; i < n; i++) {
        if (students[i].roll_no == roll_no) {
            return &students[i];
        }
    }
    return NULL;
}

// Function to add a new student
void add_student(student *students, int *n) {
    printf("Enter student data:\n");
    printf("Name: ");
    scanf("%s", students[*n].name);
    printf("Roll number: ");
    scanf("%d", &students[*n].roll_no);
    printf("Course: ");
    scanf("%s", students[*n].course);
    printf("Marks: ");
    scanf("%d", &students[*n].marks);
    (*n)++;
}

// Function to delete a student
void delete_student(student *students, int *n, int roll_no) {
    int index = -1;
    for (int i = 0; i < *n; i++) {
        if (students[i].roll_no == roll_no) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Student not found\n");
        return;
    }
    for (int i = index; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }
    (*n)--;
}

// Function to modify student data
void modify_student(student *students, int n, int roll_no) {
    student *s = search_student(students, n, roll_no);
    if (s == NULL) {
        printf("Student not found\n");
        return;
    }
    printf("Enter new student data:\n");
    printf("Name: ");
    scanf("%s", s->name);
    printf("Roll number: ");
    scanf("%d", &s->roll_no);
    printf("Course: ");
    scanf("%s", s->course);
    printf("Marks: ");
    scanf("%d", &s->marks);
}

// Function to sort students by name
void sort_students(student *students, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(students[i].name, students[j].name) > 0) {
                student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

// Function to generate report card
void generate_report_card(student *students, int n, int roll_no) {
    student *s = search_student(students, n, roll_no);
    if (s == NULL) {
        printf("Student not found\n");
        return;
    }
    printf("Report Card:\n");
    printf("Name: %s\n", s->name);
    printf("Roll number: %d\n", s->roll_no);
    printf("Course: %s\n", s->course);
    printf("Marks: %d\n", s->marks);
}

// Main function
int main() {
    int n;
    printf("Enter number of students: ");
    scanf("%d", &n);
    student students[n];
    read_students(students, n);
    display_students(students, n);
    int choice;
    do {
        printf("Enter choice:\n");
        printf("1. Add student\n");
        printf("2. Delete student\n");
        printf("3. Modify student\n");
        printf("4. Sort students\n");
        printf("5. Generate report card\n");
        printf("6. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_student(students, &n);
                break;
            case 2:
                int roll_no;
                printf("Enter roll number of student to delete: ");
                scanf("%d", &roll_no);
                delete_student(students, &n, roll_no);
                break;
            case 3:
                printf("Enter roll number of student to modify: ");
                scanf("%d", &roll_no);
                modify_student(students, n, roll_no);
                break;
            case 4:
                sort_students(students, n);
                break;
            case 5:
                printf("Enter roll number of student to generate report card: ");
                scanf("%d", &roll_no);
                generate_report_card(students, n, roll_no);
                break;
            case 6:
                write_students(students, n);
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 6);
    return 0;
}