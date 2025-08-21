//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>

#define MAX_LINE_LENGTH 1024
#define MAP_SIZE 4096

int main() {
  char line[MAX_LINE_LENGTH];
  char *map = mmap(NULL, MAP_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE, -1, 0);
  if (map == MAP_FAILED) {
    perror("mmap failed");
    return 1;
  }

  while (1) {
    printf("> ");
    fgets(line, MAX_LINE_LENGTH, stdin);
    if (line[0] == '\n') {
      continue;
    }
    // Tokenize the line
    char *token = strtok(line, " ");
    while (token != NULL) {
      if (strcmp(token, "echo") == 0) {
        char *message = strtok(NULL, " ");
        if (message != NULL) {
          printf("%s\n", message);
        }
      } else if (strcmp(token, "cat") == 0) {
        char *filename = strtok(NULL, " ");
        if (filename != NULL) {
          FILE *file = fopen(filename, "r");
          if (file != NULL) {
            char buffer[4096];
            while (fread(buffer, 1, 4096, file) > 0) {
              printf("%s", buffer);
            }
            fclose(file);
          }
        }
      } else {
        printf("Invalid command\n");
      }
      token = strtok(NULL, " ");
    }
  }

  munmap(map, MAP_SIZE);
  return 0;
}