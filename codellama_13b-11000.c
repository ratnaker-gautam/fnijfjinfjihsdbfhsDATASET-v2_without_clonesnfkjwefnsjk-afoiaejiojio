//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CSV_MAX_FIELDS 100
#define CSV_MAX_ROWS 1000

typedef struct {
  char *fields[CSV_MAX_FIELDS];
  int num_fields;
} CSVRow;

typedef struct {
  CSVRow rows[CSV_MAX_ROWS];
  int num_rows;
} CSVTable;

void csv_reader(const char *filename, CSVTable *table) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    printf("Failed to open file %s\n", filename);
    return;
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *token = strtok(line, ",");
    int row = table->num_rows;
    int col = 0;
    while (token != NULL) {
      table->rows[row].fields[col] = strdup(token);
      table->rows[row].num_fields++;
      col++;
      token = strtok(NULL, ",");
    }
    table->num_rows++;
  }

  fclose(fp);
}

int main(void) {
  CSVTable table;
  memset(&table, 0, sizeof(table));

  csv_reader("data.csv", &table);

  for (int i = 0; i < table.num_rows; i++) {
    for (int j = 0; j < table.rows[i].num_fields; j++) {
      printf("%s, ", table.rows[i].fields[j]);
    }
    printf("\n");
  }

  return 0;
}