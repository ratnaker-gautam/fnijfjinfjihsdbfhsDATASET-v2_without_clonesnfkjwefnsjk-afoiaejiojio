//Gemma-7B DATASET v1.0 Category: Database querying ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_STUDENTS 20

typedef struct Student {
  char name[50];
  int rollno;
  float marks;
} Student;

Student students[MAX_STUDENTS];

void insertStudent(Student student) {
  for (int i = 0; i < MAX_STUDENTS; i++) {
    if (students[i].rollno == 0) {
      students[i] = student;
      return;
    }
  }

  printf("Error: Student limit exceeded.\n");
  exit(1);
}

void searchStudent(int rollno) {
  for (int i = 0; i < MAX_STUDENTS; i++) {
    if (students[i].rollno == rollno) {
      printf("Name: %s\n", students[i].name);
      printf("Marks: %.2f\n", students[i].marks);
      return;
    }
  }

  printf("Error: Student not found.\n");
  exit(1);
}

int main() {
  Student student1 = {"John Doe", 123, 90.5};
  insertStudent(student1);

  Student student2 = {"Jane Doe", 456, 85.2};
  insertStudent(student2);

  searchStudent(123);
  searchStudent(456);

  return 0;
}