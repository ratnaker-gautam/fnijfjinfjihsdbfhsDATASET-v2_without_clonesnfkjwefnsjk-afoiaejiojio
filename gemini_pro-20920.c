//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The shocked file recovery guru
int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("I'm shocked! You didn't specify a file to recover!\n");
    return 1;
  }

  // Open the file
  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    printf("I'm shocked! I can't open the file '%s'!\n", argv[1]);
    return 1;
  }

  // Seek to the end of the file
  fseek(fp, 0, SEEK_END);

  // Get the file size
  long file_size = ftell(fp);

  // Allocate a buffer to store the file data
  char *buffer = (char *)malloc(file_size);
  if (buffer == NULL) {
    printf("I'm shocked! I can't allocate a buffer to store the file data!\n");
    fclose(fp);
    return 1;
  }

  // Seek to the beginning of the file
  fseek(fp, 0, SEEK_SET);

  // Read the file data into the buffer
  fread(buffer, file_size, 1, fp);

  // Close the file
  fclose(fp);

  // Open the recovered file
  fp = fopen("recovered.dat", "wb");
  if (fp == NULL) {
    printf("I'm shocked! I can't open the recovered file 'recovered.dat'!\n");
    free(buffer);
    return 1;
  }

  // Write the file data to the recovered file
  fwrite(buffer, file_size, 1, fp);

  // Close the recovered file
  fclose(fp);

  // Free the buffer
  free(buffer);

  // Done!
  printf("I'm shocked! I recovered the file '%s' to 'recovered.dat'!\n", argv[1]);
  return 0;
}