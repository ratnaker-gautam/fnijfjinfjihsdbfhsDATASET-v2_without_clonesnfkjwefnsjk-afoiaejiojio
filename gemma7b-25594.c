//Gemma-7B DATASET v1.0 Category: Error handling ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

void handle_error(int err_num)
{
  switch (err_num)
  {
    case 1:
      printf("Error 1: Invalid input.\n");
      break;
    case 2:
      printf("Error 2: Memory allocation failed.\n");
      break;
    case 3:
      printf("Error 3: File not found.\n");
      break;
    default:
      printf("Unknown error.\n");
  }
  exit(1);
}

int main()
{
  int x = 5;
  int *p = NULL;

  // Attempt to allocate memory for p
  p = malloc(x);
  if (p == NULL)
  {
    handle_error(2);
  }

  // Use the memory
  p[0] = 10;

  // Free the memory
  free(p);

  // Try to open a non-existent file
  FILE *fp = fopen("non_existent_file.txt", "r");
  if (fp == NULL)
  {
    handle_error(3);
  }

  // Read data from the file
  int data = fread(fp, 1, 1, fp);

  // Close the file
  fclose(fp);

  // Print the data
  printf("Data: %d\n", data);

  return 0;
}