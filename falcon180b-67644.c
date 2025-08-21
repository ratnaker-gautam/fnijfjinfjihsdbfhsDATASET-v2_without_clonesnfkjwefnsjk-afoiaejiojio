//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>

#define PAGE_SIZE 4096
#define MAX_SIZE 1000000

int main(int argc, char **argv) {
  if (argc!= 2) {
    printf("Usage: %s <file_path>\n", argv[0]);
    exit(1);
  }

  int fd = open(argv[1], O_RDONLY);
  if (fd == -1) {
    printf("Error opening file\n");
    exit(1);
  }

  struct stat st;
  if (fstat(fd, &st) == -1) {
    printf("Error getting file size\n");
    exit(1);
  }

  int file_size = st.st_size;
  if (file_size > MAX_SIZE) {
    printf("File size exceeds maximum limit of %d bytes\n", MAX_SIZE);
    exit(1);
  }

  char *file_data = mmap(NULL, file_size, PROT_READ, MAP_PRIVATE, fd, 0);
  if (file_data == MAP_FAILED) {
    printf("Error mapping file\n");
    exit(1);
  }

  int num_pages = file_size / PAGE_SIZE + ((file_size % PAGE_SIZE)? 1 : 0);
  for (int i = 0; i < num_pages; i++) {
    madvise(file_data + i * PAGE_SIZE, PAGE_SIZE, MADV_SEQUENTIAL);
  }

  for (int i = 0; i < num_pages; i++) {
    if (msync(file_data + i * PAGE_SIZE, PAGE_SIZE, MS_ASYNC | MS_INVALIDATE) == -1) {
      printf("Error invalidating page\n");
      exit(1);
    }
  }

  munmap(file_data, file_size);
  close(fd);

  printf("File optimized for boot time\n");
  return 0;
}