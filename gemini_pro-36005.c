//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define CHECKSUM_SIZE 16

typedef unsigned char byte;

byte checksum(const void *data, size_t size) {
  byte sum = 0;
  for (size_t i = 0; i < size; i++) {
    sum += ((byte *)data)[i];
  }
  return sum;
}

void print_checksum(const void *data, size_t size) {
  byte csum = checksum(data, size);
  printf("Checksum: %02x\n", csum);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  fseek(fp, 0, SEEK_END);
  size_t size = ftell(fp);
  rewind(fp);

  byte *data = (byte *)malloc(size);
  if (data == NULL) {
    perror("malloc");
    fclose(fp);
    return EXIT_FAILURE;
  }

  if (fread(data, 1, size, fp) != size) {
    perror("fread");
    free(data);
    fclose(fp);
    return EXIT_FAILURE;
  }

  fclose(fp);

  print_checksum(data, size);

  free(data);

  return EXIT_SUCCESS;
}