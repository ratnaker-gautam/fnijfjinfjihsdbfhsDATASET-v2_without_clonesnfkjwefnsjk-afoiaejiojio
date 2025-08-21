//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100

typedef struct Record {
  char name[50];
  int age;
  double salary;
} Record;

Record records[MAX_RECORDS];

void insertRecord(char *name, int age, double salary) {
  Record newRecord;
  strcpy(newRecord.name, name);
  newRecord.age = age;
  newRecord.salary = salary;

  for (int i = 0; i < MAX_RECORDS; i++) {
    if (records[i].name == NULL) {
      records[i] = newRecord;
      return;
    }
  }

  printf("Error: Record insertion failed.\n");
}

void searchRecord(char *name) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (records[i].name != NULL && strcmp(records[i].name, name) == 0) {
      printf("Name: %s\n", records[i].name);
      printf("Age: %d\n", records[i].age);
      printf("Salary: %.2lf\n", records[i].salary);
      return;
    }
  }

  printf("Error: Record not found.\n");
}

int main() {
  insertRecord("John Doe", 25, 50000);
  insertRecord("Jane Doe", 30, 60000);
  insertRecord("Peter Pan", 12, 20000);

  searchRecord("John Doe");

  return 0;
}