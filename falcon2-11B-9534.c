//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
  if (argc!= 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  char *filename = argv[1];
  struct stat st;
  if (stat(filename, &st) == -1) {
    fprintf(stderr, "Error: %s does not exist.\n", filename);
    return 1;
  }

  if (!S_ISREG(st.st_mode)) {
    fprintf(stderr, "Error: %s is not a regular file.\n", filename);
    return 1;
  }

  FILE *file = fopen(filename, "r");
  if (!file) {
    fprintf(stderr, "Error: Failed to open file %s.\n", filename);
    return 1;
  }

  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), file)) {
    char *line = strchr(buffer, '\n');
    if (line) {
      *line = '\0';
    }

    size_t length = strlen(buffer);
    for (size_t i = 0; i < length; i++) {
      if (buffer[i] == '.' && buffer[i + 1] == '.') {
        buffer[i] = '\0';
        buffer[i + 1] = '\0';
      }
    }

    if (strstr(buffer, "virus")!= NULL) {
      fprintf(stderr, "Warning: Virus found in %s.\n", filename);
    }
  }

  fclose(file);
  return 0;
}