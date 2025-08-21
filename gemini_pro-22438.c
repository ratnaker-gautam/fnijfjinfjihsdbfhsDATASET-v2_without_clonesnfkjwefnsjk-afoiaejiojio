//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50

typedef struct {
  char data[MAX_FIELD_SIZE];
} Field;

typedef struct {
  Field fields[MAX_FIELD_SIZE];
  int numFields;
} Record;

typedef struct {
  Record records[MAX_RECORDS];
  int numRecords;
} Database;

Database db;

void initDatabase() {
  db.numRecords = 0;
}

void addRecord(char *data) {
  if (db.numRecords >= MAX_RECORDS) {
    printf("Error: Database is full!\n");
    return;
  }

  Record *record = &db.records[db.numRecords++];
  record->numFields = 0;

  char *field = strtok(data, ",");
  while (field != NULL) {
    strcpy(record->fields[record->numFields++].data, field);
    field = strtok(NULL, ",");
  }
}

void printDatabase() {
  for (int i = 0; i < db.numRecords; i++) {
    Record *record = &db.records[i];
    for (int j = 0; j < record->numFields; j++) {
      printf("%s ", record->fields[j].data);
    }
    printf("\n");
  }
}

int main() {
  initDatabase();

  addRecord("John,Doe,123 Main Street,Anytown,USA");
  addRecord("Jane,Smith,456 Elm Street,Anytown,USA");
  addRecord("Bill,Jones,789 Oak Street,Anytown,USA");

  printDatabase();

  return 0;
}