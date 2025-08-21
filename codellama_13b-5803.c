//Code Llama-13B DATASET v1.0 Category: File handling ; Style: introspective
/*
 * Program: File Handling Example
 * Author: [Your Name]
 * Date: [Today's Date]
 *
 * Description: This program demonstrates file handling in C. It shows how to create,
 *              open, read, write, and close files. It also demonstrates how to use
 *              file pointers and seek to position in the file.
 */

#include <stdio.h>
#include <stdlib.h>

int main() {
  // Create a file pointer
  FILE *fp;

  // Create a new file
  fp = fopen("example.txt", "w");
  if (fp == NULL) {
    printf("Error: Unable to create file\n");
    return 1;
  }

  // Write to the file
  fprintf(fp, "Hello, World!\n");

  // Close the file
  fclose(fp);

  // Open the file for reading
  fp = fopen("example.txt", "r");
  if (fp == NULL) {
    printf("Error: Unable to open file for reading\n");
    return 1;
  }

  // Read from the file
  char buf[100];
  while (fgets(buf, sizeof(buf), fp) != NULL) {
    printf("%s", buf);
  }

  // Close the file
  fclose(fp);

  // Seek to a specific position in the file
  fp = fopen("example.txt", "r+");
  if (fp == NULL) {
    printf("Error: Unable to open file for reading and writing\n");
    return 1;
  }

  // Seek to the end of the file
  fseek(fp, 0, SEEK_END);

  // Write to the file
  fprintf(fp, "Goodbye, World!\n");

  // Close the file
  fclose(fp);

  return 0;
}