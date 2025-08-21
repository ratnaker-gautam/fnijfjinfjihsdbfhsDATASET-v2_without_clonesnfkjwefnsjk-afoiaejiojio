//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: Ada Lovelace
// csv_reader.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

typedef struct {
  char *field[10];
  int field_count;
} csv_row;

void parse_csv(const char *csv_file, csv_row *row) {
  FILE *file = fopen(csv_file, "r");
  if (file == NULL) {
    printf("Error opening file: %s\n", csv_file);
    return;
  }

  char buf[BUF_SIZE];
  while (fgets(buf, BUF_SIZE, file) != NULL) {
    char *token = strtok(buf, ",");
    int i = 0;
    while (token != NULL) {
      row->field[i++] = token;
      token = strtok(NULL, ",");
    }
    row->field_count = i;
  }

  fclose(file);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <csv_file>\n", argv[0]);
    return 1;
  }

  csv_row row;
  parse_csv(argv[1], &row);

  for (int i = 0; i < row.field_count; i++) {
    printf("%s,", row.field[i]);
  }
  printf("\n");

  return 0;
}