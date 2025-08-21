//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int id;
  char name[50];
  float grade;
} Student;

void read_csv(char* filename, Student* students, int capacity) {
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    printf("Error: Could not open file '%s'.\n", filename);
    exit(1);
  }

  char line[256];
  int num_students = 0;

  while (fgets(line, sizeof(line), file)!= NULL) {
    if (num_students >= capacity) {
      printf("Error: Too many students in file.\n");
      exit(1);
    }

    char* token = strtok(line, ",");
    if (token == NULL) {
      continue;
    }

    int id = atoi(token);

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    strncpy(students[num_students].name, token, sizeof(students[num_students].name));

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    students[num_students].grade = atof(token);

    num_students++;
  }

  fclose(file);
}

void print_students(Student* students, int num_students) {
  printf("ID\tName\tGrade\n");
  for (int i = 0; i < num_students; i++) {
    printf("%d\t%s\t%.2f\n", students[i].id, students[i].name, students[i].grade);
  }
}

int main() {
  Student students[100];
  int num_students = 0;

  read_csv("students.csv", students, sizeof(students)/sizeof(students[0]));

  print_students(students, num_students);

  return 0;
}