//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10

typedef struct Record {
  char name[20];
  int age;
  float salary;
} Record;

Record records[MAX_RECORDS];

void insertRecord(char *name, int age, float salary) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (records[i].name[0] == '\0') {
      strcpy(records[i].name, name);
      records[i].age = age;
      records[i].salary = salary;
      return;
    }
  }

  printf("Error: Database full!\n");
}

void searchRecords(char *name) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (strcmp(records[i].name, name) == 0) {
      printf("Name: %s\n", records[i].name);
      printf("Age: %d\n", records[i].age);
      printf("Salary: %.2f\n", records[i].salary);
      return;
    }
  }

  printf("Record not found.\n");
}

int main() {
  insertRecord("John Doe", 25, 50000.0);
  insertRecord("Jane Doe", 30, 60000.0);
  insertRecord("Bill Smith", 40, 70000.0);

  searchRecords("John Doe");
  searchRecords("Jane Doe");

  return 0;
}