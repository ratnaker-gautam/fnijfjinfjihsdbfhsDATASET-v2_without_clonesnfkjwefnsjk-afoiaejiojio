//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

#define BLOCK_SIZE 512
#define MAX_BLOCKS 1024
#define MAX_FILES 10

typedef struct {
  char name[20];
  int size;
  int blocks[MAX_BLOCKS];
} file_t;

typedef struct {
  int num_files;
  file_t files[MAX_FILES];
} directory_t;

int main(int argc, char *argv[])
{
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <disk image> <output directory>\n", argv[0]);
    return 1;
  }

  char *disk_image = argv[1];
  char *output_directory = argv[2];

  int fd = open(disk_image, O_RDONLY);
  if (fd < 0) {
    perror("open");
    return 1;
  }

  directory_t directory;
  if (read(fd, &directory, sizeof(directory)) != sizeof(directory)) {
    perror("read");
    return 1;
  }

  mkdir(output_directory, 0755);

  for (int i = 0; i < directory.num_files; i++) {
    file_t file = directory.files[i];

    char *filename = malloc(strlen(file.name) + 1);
    strcpy(filename, file.name);

    char *filepath = malloc(strlen(output_directory) + strlen(filename) + 1);
    strcpy(filepath, output_directory);
    strcat(filepath, "/");
    strcat(filepath, filename);

    int fd = open(filepath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
      perror("open");
      return 1;
    }

    for (int j = 0; j < file.size / BLOCK_SIZE; j++) {
      char block[BLOCK_SIZE];
      if (lseek(fd, file.blocks[j] * BLOCK_SIZE, SEEK_SET) < 0) {
        perror("lseek");
        return 1;
      }
      if (read(fd, block, BLOCK_SIZE) != BLOCK_SIZE) {
        perror("read");
        return 1;
      }
      if (write(fd, block, BLOCK_SIZE) != BLOCK_SIZE) {
        perror("write");
        return 1;
      }
    }

    close(fd);
    free(filename);
    free(filepath);
  }

  close(fd);

  return 0;
}