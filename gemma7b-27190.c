//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 10

typedef struct Record {
  char name[20];
  int age;
  float salary;
} Record;

Record records[MAX_RECORDS];

void insertRecord(Record record) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (records[i].name[0] == '\0') {
      records[i] = record;
      return;
    }
  }

  printf("Error: Record insertion failed.\n");
}

void printRecords() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (records[i].name[0] != '\0') {
      printf("Name: %s, Age: %d, Salary: %.2f\n", records[i].name, records[i].age, records[i].salary);
    }
  }
}

int main() {
  Record newRecord;

  newRecord.name[0] = 'J';
  newRecord.name[1] = 'a';
  newRecord.name[2] = 'n';
  newRecord.age = 25;
  newRecord.salary = 50000.00;

  insertRecord(newRecord);

  newRecord.name[0] = 'S';
  newRecord.name[1] = 'a';
  newRecord.name[2] = 'r';
  newRecord.age = 30;
  newRecord.salary = 60000.00;

  insertRecord(newRecord);

  printRecords();

  return 0;
}