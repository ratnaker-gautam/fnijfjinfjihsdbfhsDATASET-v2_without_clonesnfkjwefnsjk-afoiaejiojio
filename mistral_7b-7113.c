//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLUMNS 10
#define MAX_LINE_LENGTH 256

char **tokens;
char line[MAX_LINE_LENGTH];
char **columns;
int num_columns;
int row_index;

void read_csv_file(FILE *file) {
  int column_index;
  char *delimiter = ",";
  char *token;

  fgets(line, sizeof(line), file);
  row_index = 0;

  column_index = 0;
  tokens = malloc(MAX_COLUMNS * sizeof(char *));
  columns = malloc(MAX_COLUMNS * sizeof(char *));

  while (row_index < MAX_COLUMNS && column_index < MAX_LINE_LENGTH) {
    token = strtok(line, delimiter);
    if (token != NULL) {
      tokens[column_index] = token;
      num_columns = ++column_index;
      if (num_columns >= MAX_COLUMNS) {
        break;
      }
    }
    if (token == NULL) {
      break;
    }
    fgets(line, sizeof(line), file);
    row_index++;
    column_index = 0;
  }

  if (row_index > 0) {
    columns = realloc(columns, num_columns * sizeof(char *));
    for (int i = 0; i < num_columns; i++) {
      columns[i] = malloc(strlen(tokens[i]) + 1);
      strcpy(columns[i], tokens[i]);
    }
    printf_columns(columns, num_columns);
    free(tokens);
    free(columns);
  }
}

void printf_columns(char **columns, int num_columns) {
  for (int i = 0; i < num_columns; i++) {
    printf("%s ", columns[i]);
  }
  printf("\n");
}

int main(int argc, char **argv) {
  FILE *file;

  if (argc != 2) {
    printf("Usage: %s <csv_file>\n", argv[0]);
    return 1;
  }

  file = fopen(argv[1], "r");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  read_csv_file(file);
  fclose(file);
  return 0;
}