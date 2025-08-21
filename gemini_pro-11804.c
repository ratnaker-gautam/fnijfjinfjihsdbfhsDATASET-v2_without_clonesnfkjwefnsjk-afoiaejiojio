//GEMINI-pro DATASET v1.0 Category: System administration ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char** argv) {
  if(argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  int fd = open(argv[1], O_RDONLY);
  if(fd < 0) {
    perror("open");
    return 1;
  }

  struct stat st;
  if(fstat(fd, &st) < 0) {
    perror("fstat");
    close(fd);
    return 1;
  }

  char* buf = malloc(st.st_size);
  if(buf == NULL) {
    perror("malloc");
    close(fd);
    return 1;
  }

  if(read(fd, buf, st.st_size) != st.st_size) {
    perror("read");
    free(buf);
    close(fd);
    return 1;
  }

  close(fd);

  int i;
  for(i = 0; i < st.st_size; i++) {
    if((i + 1) % 16 == 0)
      printf("%02x\n", buf[i]);
    else
      printf("%02x ", buf[i]);
  }

  free(buf);

  return 0;
}