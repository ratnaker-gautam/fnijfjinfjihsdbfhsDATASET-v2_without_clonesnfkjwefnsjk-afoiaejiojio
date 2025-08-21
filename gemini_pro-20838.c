//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define NUM_BLOCKS 1024

int main() {
  // Open the boot image file.
  int fd = open("boot.img", O_RDONLY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Read the boot image into memory.
  char *buf = malloc(BLOCK_SIZE * NUM_BLOCKS);
  if (buf == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }
  if (read(fd, buf, BLOCK_SIZE * NUM_BLOCKS) != BLOCK_SIZE * NUM_BLOCKS) {
    perror("read");
    return EXIT_FAILURE;
  }
  close(fd);

  // Find the first non-empty block.
  int first_block = -1;
  for (int i = 0; i < NUM_BLOCKS; i++) {
    if (memcmp(buf + i * BLOCK_SIZE, "\0\0\0\0\0\0\0\0", 8) != 0) {
      first_block = i;
      break;
    }
  }

  // If there is no non-empty block, then the boot image is empty.
  if (first_block == -1) {
    printf("Boot image is empty.\n");
    return EXIT_SUCCESS;
  }

  // Find the last non-empty block.
  int last_block = -1;
  for (int i = NUM_BLOCKS - 1; i >= 0; i--) {
    if (memcmp(buf + i * BLOCK_SIZE, "\0\0\0\0\0\0\0\0", 8) != 0) {
      last_block = i;
      break;
    }
  }

  // Compute the size of the valid data in the boot image.
  int size = (last_block - first_block + 1) * BLOCK_SIZE;

  // Create a new file to store the optimized boot image.
  fd = open("boot-optimized.img", O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Write the valid data to the new file.
  if (write(fd, buf + first_block * BLOCK_SIZE, size) != size) {
    perror("write");
    return EXIT_FAILURE;
  }
  close(fd);

  // Free the memory used to store the boot image.
  free(buf);

  return EXIT_SUCCESS;
}