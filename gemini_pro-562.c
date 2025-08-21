//GEMINI-pro DATASET v1.0 Category: System administration ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // Check if the user provided a file name.
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Get the file name from the command line.
  char *filename = argv[1];

  // Check if the file exists.
  struct stat st;
  if (stat(filename, &st) != 0) {
    printf("Error: File %s does not exist.\n", filename);
    return 1;
  }

  // Check if the file is a regular file.
  if (!S_ISREG(st.st_mode)) {
    printf("Error: File %s is not a regular file.\n", filename);
    return 1;
  }

  // Check if the file is writable.
  if (access(filename, W_OK) != 0) {
    printf("Error: File %s is not writable.\n", filename);
    return 1;
  }

  // Open the file for writing.
  FILE *fp = fopen(filename, "w");
  if (fp == NULL) {
    printf("Error: Could not open file %s for writing.\n", filename);
    return 1;
  }

  // Write the following text to the file:
  //
  // This file was created by the C program "write_file.c".
  const char *text = "This file was created by the C program \"write_file.c\".";
  fwrite(text, strlen(text), 1, fp);

  // Close the file.
  fclose(fp);

  // Print a success message.
  printf("File %s was successfully written.\n", filename);

  return 0;
}