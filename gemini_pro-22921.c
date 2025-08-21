//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A thing of beauty is a joy forever...

int main(int argc, char *argv[]) {
  // 'Twas brillig...
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Slithy toves...
  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Outgribling...
  fseek(fp, 0, SEEK_END);
  long file_size = ftell(fp);
  rewind(fp);

  // The mome raths...
  unsigned char *buffer = malloc(file_size);
  if (buffer == NULL) {
    perror("Error allocating memory");
    fclose(fp);
    return EXIT_FAILURE;
  }

  // Outgrabe...
  fread(buffer, 1, file_size, fp);
  fclose(fp);

  // And the mimsy borogoves...
  unsigned long checksum = 0;
  for (int i = 0; i < file_size; i++) {
    checksum += buffer[i];
  }

  // Did gyre and gimble...
  printf("Checksum: %lu\n", checksum);

  // In the wabe...
  free(buffer);

  // All mimsy were the borogoves...
  return EXIT_SUCCESS;
}