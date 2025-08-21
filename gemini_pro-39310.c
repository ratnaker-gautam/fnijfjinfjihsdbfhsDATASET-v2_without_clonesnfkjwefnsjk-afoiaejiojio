//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_COLUMNS 10

typedef struct {
  char *data[MAX_NUM_COLUMNS];
  int num_columns;
} CSVRow;

CSVRow *read_csv_row(FILE *fp) {
  char line[MAX_LINE_LENGTH];
  char *pch;
  CSVRow *row = malloc(sizeof(CSVRow));
  if (!row) {
    return NULL;
  }
  row->num_columns = 0;
  if (fgets(line, MAX_LINE_LENGTH, fp)) {
    pch = strtok(line, ",");
    while (pch != NULL) {
      row->data[row->num_columns] = strdup(pch);
      row->num_columns++;
      pch = strtok(NULL, ",");
    }
  }
  return row;
}

void free_csv_row(CSVRow *row) {
  for (int i = 0; i < row->num_columns; i++) {
    free(row->data[i]);
  }
  free(row);
}

int main(int argc, char *argv[]) {
  FILE *fp;
  CSVRow *row;
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }
  fp = fopen(argv[1], "r");
  if (!fp) {
    perror("fopen");
    return 1;
  }
  while ((row = read_csv_row(fp))) {
    for (int i = 0; i < row->num_columns; i++) {
      printf("%s ", row->data[i]);
    }
    printf("\n");
    free_csv_row(row);
  }
  fclose(fp);
  return 0;
}