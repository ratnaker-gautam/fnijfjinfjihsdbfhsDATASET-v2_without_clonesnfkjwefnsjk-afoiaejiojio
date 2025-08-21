//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: puzzling
/*
 * A puzzling CSV reader program
 */
#include <stdio.h>
#include <string.h>

int main() {
  char line[100];
  char field[100];
  int i, j;
  int fields = 0;
  int lines = 0;
  FILE *fp;

  fp = fopen("data.csv", "r");

  if (fp == NULL) {
    printf("Error opening file\n");
    return 1;
  }

  while (fgets(line, sizeof(line), fp) != NULL) {
    fields = 0;
    i = 0;

    while (line[i] != '\0' && line[i] != '\n') {
      if (line[i] == ',') {
        fields++;
        i++;
      }
      else {
        j = i;
        while (line[j] != '\0' && line[j] != ',' && line[j] != '\n') {
          j++;
        }
        strncpy(field, line + i, j - i);
        field[j - i] = '\0';
        printf("%s\n", field);
        i = j;
      }
    }

    lines++;
  }

  fclose(fp);

  printf("Lines: %d\nFields: %d\n", lines, fields);

  return 0;
}