//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_COLUMNS 10

typedef struct {
  char* data[MAX_NUM_COLUMNS];
  int num_columns;
} csv_row;

void read_csv(char* filename, csv_row* rows, int* num_rows) {
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    exit(1);
  }

  char line[MAX_LINE_LENGTH];
  int row_num = 0;
  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    char* token = strtok(line, ",");
    int column_num = 0;
    while (token != NULL) {
      rows[row_num].data[column_num] = token;
      token = strtok(NULL, ",");
      column_num++;
    }
    rows[row_num].num_columns = column_num;
    row_num++;
  }
  *num_rows = row_num;
  fclose(file);
}

int main() {
  csv_row rows[100];
  int num_rows;
  read_csv("data.csv", rows, &num_rows);

  for (int i = 0; i < num_rows; i++) {
    for (int j = 0; j < rows[i].num_columns; j++) {
      printf("%s,", rows[i].data[j]);
    }
    printf("\n");
  }

  return 0;
}