//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 100
#define MAX_ROWS 1000

struct csv_row {
  char *data[MAX_COLUMNS];
  int num_columns;
};

struct csv_table {
  struct csv_row rows[MAX_ROWS];
  int num_rows;
};

struct csv_table *read_csv(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    return NULL;
  }

  struct csv_table *table = malloc(sizeof(struct csv_table));
  if (!table) {
    fclose(file);
    return NULL;
  }

  table->num_rows = 0;

  char line[1024];
  while (fgets(line, sizeof(line), file)) {
    struct csv_row *row = &table->rows[table->num_rows++];

    char *token = strtok(line, ",");
    int column = 0;
    while (token && column < MAX_COLUMNS) {
      row->data[column] = strdup(token);
      column++;
      token = strtok(NULL, ",");
    }
    row->num_columns = column;
  }

  fclose(file);
  return table;
}

void free_csv(struct csv_table *table) {
  for (int i = 0; i < table->num_rows; i++) {
    for (int j = 0; j < table->rows[i].num_columns; j++) {
      free(table->rows[i].data[j]);
    }
  }
  free(table);
}

void print_csv(struct csv_table *table) {
  for (int i = 0; i < table->num_rows; i++) {
    for (int j = 0; j < table->rows[i].num_columns; j++) {
      printf("%s,", table->rows[i].data[j]);
    }
    printf("\n");
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  struct csv_table *table = read_csv(argv[1]);
  if (!table) {
    printf("Error reading CSV file.\n");
    return 1;
  }

  print_csv(table);

  free_csv(table);

  printf("CSV file processed successfully.\n");
  return 0;
}