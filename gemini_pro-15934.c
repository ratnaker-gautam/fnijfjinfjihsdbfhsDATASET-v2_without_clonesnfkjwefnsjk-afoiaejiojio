//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Calculate the checksum of a string using the Fletcher-8 algorithm
uint16_t fletcher8(const char *data, size_t len) {
  uint16_t sum1 = 0xff, sum2 = 0xff;
  for (size_t i = 0; i < len; i++) {
    sum1 += data[i];
    sum2 += sum1;
  }
  return (sum1 << 8) | sum2;
}

// Calculate the checksum of a file using the Fletcher-8 algorithm
uint16_t fletcher8_file(const char *filename) {
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    perror("Error opening file");
    return 0;
  }

  fseek(file, 0, SEEK_END);
  size_t len = ftell(file);
  fseek(file, 0, SEEK_SET);

  char *data = malloc(len);
  if (data == NULL) {
    perror("Error allocating memory");
    fclose(file);
    return 0;
  }

  fread(data, 1, len, file);
  fclose(file);

  uint16_t checksum = fletcher8(data, len);
  free(data);
  return checksum;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  uint16_t checksum = fletcher8_file(argv[1]);
  printf("Checksum: %04x\n", checksum);
  return 0;
}