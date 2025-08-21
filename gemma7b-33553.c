//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  int n_records = 0;
  FILE *fp = NULL;
  char filename[256] = "mydatabase.db";

  fp = fopen(filename, "r");
  if (fp == NULL) {
    fp = fopen(filename, "w");
    n_records = 0;
  } else {
    n_records = read_records(fp);
  }

  printf("Number of records: %d\n", n_records);

  // Insert a new record
  insert_record(fp, "John Doe", 30, "New York");

  // Update a record
  update_record(fp, "Jane Doe", 25, "Los Angeles");

  // Delete a record
  delete_record(fp, "Peter Pan");

  fclose(fp);

  return 0;
}

int read_records(FILE *fp) {
  int n_records = 0;
  char line[256] = "";

  while (fgets(line, 256, fp) != NULL) {
    n_records++;
  }

  return n_records;
}

void insert_record(FILE *fp, char *name, int age, char *address) {
  fprintf(fp, "%s, %d, %s\n", name, age, address);
}

void update_record(FILE *fp, char *name, int new_age, char *new_address) {
  char line[256] = "";
  int found = 0;

  while (fgets(line, 256, fp) != NULL) {
    if (strcmp(line, name) == 0) {
      found = 1;
      fprintf(fp, "%s, %d, %s\n", name, new_age, new_address);
    } else {
      fprintf(fp, line);
    }
  }

  if (!found) {
    printf("Error: Record not found.\n");
  }
}

void delete_record(FILE *fp, char *name) {
  char line[256] = "";
  int found = 0;

  while (fgets(line, 256, fp) != NULL) {
    if (strcmp(line, name) == 0) {
      found = 1;
    } else {
      fprintf(fp, line);
    }
  }

  if (!found) {
    printf("Error: Record not found.\n");
  } else {
    fprintf(fp, "Record deleted.\n");
  }
}