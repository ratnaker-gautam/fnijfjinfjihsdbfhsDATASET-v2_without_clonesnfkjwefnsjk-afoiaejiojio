//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  // Open image file
  int fd = open(argv[1], O_RDONLY);
  if (fd == -1) {
    perror("open");
    return 1;
  }

  // Get image size
  struct stat statbuf;
  if (fstat(fd, &statbuf) == -1) {
    perror("fstat");
    close(fd);
    return 1;
  }

  // Read image data
  char *data = malloc(statbuf.st_size);
  if (data == NULL) {
    perror("malloc");
    close(fd);
    return 1;
  }
  if (read(fd, data, statbuf.st_size) != statbuf.st_size) {
    perror("read");
    close(fd);
    free(data);
    return 1;
  }

  // Close image file
  close(fd);

  // Display image size
  printf("Image size: %d bytes\n", statbuf.st_size);

  // Display image data
  printf("Image data:\n");
  for (int i = 0; i < statbuf.st_size; i++) {
    printf("%02x ", data[i]);
    if ((i + 1) % 16 == 0) {
      printf("\n");
    }
  }

  // Free memory
  free(data);

  return 0;
}