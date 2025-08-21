//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 128

typedef struct {
  char field1[MAX_FIELD_LENGTH];
  char field2[MAX_FIELD_LENGTH];
  char field3[MAX_FIELD_LENGTH];
} record_t;

int read_csv_record(FILE *fp, record_t *record) {
  char line[MAX_LINE_LENGTH];
  char *p = NULL;
  char *field[3];
  int i = 0;

  if (fgets(line, sizeof(line), fp) == NULL) {
    return 0;
  }

  p = strtok(line, ",");
  while (p != NULL && i < 3) {
    field[i] = p;
    i++;
    p = strtok(NULL, ",");
  }

  if (i < 3) {
    return 0;
  }

  strncpy(record->field1, field[0], MAX_FIELD_LENGTH);
  strncpy(record->field2, field[1], MAX_FIELD_LENGTH);
  strncpy(record->field3, field[2], MAX_FIELD_LENGTH);

  return 1;
}

int main(void) {
  FILE *fp;
  record_t record;
  int i = 0;

  fp = fopen("data.csv", "r");
  if (fp == NULL) {
    fprintf(stderr, "Error opening file.\n");
    return 1;
  }

  while (read_csv_record(fp, &record)) {
    printf("Record %d: %s, %s, %s\n", i + 1, record.field1, record.field2, record.field3);
    i++;
  }

  fclose(fp);
  return 0;
}