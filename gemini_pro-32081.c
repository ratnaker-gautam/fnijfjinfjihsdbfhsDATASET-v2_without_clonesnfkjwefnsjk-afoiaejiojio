//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 10

typedef struct {
  char *fields[MAX_FIELDS];
  int num_fields;
} record_t;

typedef struct {
  record_t records[MAX_RECORDS];
  int num_records;
} csv_t;

csv_t *csv_new() {
  csv_t *csv = malloc(sizeof(csv_t));
  if (csv == NULL) {
    return NULL;
  }

  csv->num_records = 0;

  return csv;
}

void csv_free(csv_t *csv) {
  for (int i = 0; i < csv->num_records; i++) {
    for (int j = 0; j < csv->records[i].num_fields; j++) {
      free(csv->records[i].fields[j]);
    }
  }

  free(csv);
}

int csv_load(csv_t *csv, const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return -1;
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp)) {
    record_t record;
    record.num_fields = 0;

    char *field = strtok(line, ",");
    while (field) {
      record.fields[record.num_fields] = strdup(field);
      record.num_fields++;
      field = strtok(NULL, ",");
    }

    csv->records[csv->num_records] = record;
    csv->num_records++;
  }

  fclose(fp);

  return 0;
}

void csv_print(csv_t *csv) {
  for (int i = 0; i < csv->num_records; i++) {
    for (int j = 0; j < csv->records[i].num_fields; j++) {
      printf("%s,", csv->records[i].fields[j]);
    }
    printf("\n");
  }
}

int main() {
  csv_t *csv = csv_new();
  if (csv == NULL) {
    return EXIT_FAILURE;
  }

  if (csv_load(csv, "data.csv") != 0) {
    csv_free(csv);
    return EXIT_FAILURE;
  }

  csv_print(csv);

  csv_free(csv);

  return EXIT_SUCCESS;
}