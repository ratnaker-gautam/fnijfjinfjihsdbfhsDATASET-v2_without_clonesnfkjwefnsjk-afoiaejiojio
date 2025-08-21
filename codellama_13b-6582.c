//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: complete
/*
 * Example C Program: Building a CSV Reader
 *
 * Author:
 * Date:
 *
 * Description:
 * This program demonstrates how to build a CSV reader in C.
 * The program reads a CSV file and displays the contents on the screen.
 *
 * Compile with: gcc -o csv_reader csv_reader.c
 * Run with: ./csv_reader <input_file.csv>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 64
#define DELIMITER ','

int main(int argc, char *argv[]) {
  FILE *fp;
  char line[MAX_LINE_LENGTH];
  char field[MAX_FIELD_LENGTH];
  int i, j;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <input_file.csv>\n", argv[0]);
    return 1;
  }

  fp = fopen(argv[1], "r");
  if (fp == NULL) {
    fprintf(stderr, "Error opening file %s\n", argv[1]);
    return 1;
  }

  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    i = 0;
    j = 0;
    while (line[i] != '\0') {
      if (line[i] != DELIMITER) {
        field[j++] = line[i];
      } else {
        field[j] = '\0';
        printf("%s\t", field);
        j = 0;
      }
      i++;
    }
    printf("\n");
  }

  fclose(fp);
  return 0;
}