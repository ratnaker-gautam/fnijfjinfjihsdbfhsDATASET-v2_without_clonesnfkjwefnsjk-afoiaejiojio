//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of students
#define NUM_STUDENTS 10

// Define the maximum number of marks for each student
#define MAX_MARKS 100

// Create an array of student marks
int student_marks[NUM_STUDENTS][MAX_MARKS];

// Calculate the average mark for each student
int calculate_average_mark(int student_id) {
  int total_marks = 0;
  for (int i = 0; i < MAX_MARKS; i++) {
    if (student_marks[student_id][i] != -1) {
      total_marks += student_marks[student_id][i];
    }
  }
  return total_marks / NUM_STUDENTS;
}

// Print the student marks
void print_marks(int student_id) {
  printf("Student ID: %d\n", student_id);
  for (int i = 0; i < MAX_MARKS; i++) {
    printf("Mark: %d\n", student_marks[student_id][i]);
  }
}

int main() {
  // Initialize the student marks
  for (int i = 0; i < NUM_STUDENTS; i++) {
    for (int j = 0; j < MAX_MARKS; j++) {
      student_marks[i][j] = -1;
    }
  }

  // Enter the student marks
  printf("Enter the student marks:\n");
  for (int i = 0; i < NUM_STUDENTS; i++) {
    for (int j = 0; j < MAX_MARKS; j++) {
      scanf("%d", &student_marks[i][j]);
    }
  }

  // Calculate the average mark for each student
  for (int i = 0; i < NUM_STUDENTS; i++) {
    printf("Average mark: %d\n", calculate_average_mark(i));
  }

  // Print the student marks
  print_marks(0);

  return 0;
}