//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Calculate the checksum of a string using the Fletcher-32 algorithm
unsigned long fletcher32(const unsigned char *data, size_t length) {
  unsigned long sum1 = 0xffff, sum2 = 0xffff;
  size_t index;

  for (index = 0; index < length; ++index) {
    sum1 = (sum1 + data[index]) % 65535;
    sum2 = (sum2 + sum1) % 65535;
  }

  return (sum2 << 16) | sum1;
}

// Calculate the checksum of a file using the Fletcher-32 algorithm
unsigned long fletcher32_file(const char *filename) {
  FILE *file = fopen(filename, "rb");
  unsigned long checksum;
  unsigned char buffer[4096];
  size_t bytes_read;

  if (file == NULL) {
    perror("Error opening file");
    return 0;
  }

  checksum = 0xffff;
  while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
    checksum = fletcher32(buffer, bytes_read);
  }

  fclose(file);

  return checksum;
}

// Print the usage information
void usage(const char *program_name) {
  printf("Usage: %s <filename>\n", program_name);
  printf("Calculates the Fletcher-32 checksum of a file.\n");
}

// Main function
int main(int argc, char **argv) {
  unsigned long checksum;

  if (argc != 2) {
    usage(argv[0]);
    return EXIT_FAILURE;
  }

  checksum = fletcher32_file(argv[1]);
  printf("Checksum: %08lx\n", checksum);

  return EXIT_SUCCESS;
}