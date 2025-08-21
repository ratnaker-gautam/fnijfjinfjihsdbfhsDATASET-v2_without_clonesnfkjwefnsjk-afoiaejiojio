//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIGNATURE "ILOVEYOU"

int scan_file(char *filename) {
  FILE *fp;
  char buffer[1024];
  int i, found = 0;

  fp = fopen(filename, "rb");
  if (fp == NULL) {
    printf("Error opening file %s\n", filename);
    return -1;
  }

  while (fread(buffer, 1, 1024, fp) > 0) {
    for (i = 0; i < 1024; i++) {
      if (buffer[i] == SIGNATURE[0] && strncmp(&buffer[i], 
SIGNATURE, strlen(SIGNATURE)) == 0) {
        found = 1;
        break;
      }
    }
    if (found) {
      break;
    }
  }

  fclose(fp);

  return found;
}

int main(int argc, char **argv) {
  int i, found = 0;

  if (argc < 2) {
    printf("Usage: %s <filename> [filename]...\n", argv[0]);
    return -1;
  }

  for (i = 1; i < argc; i++) {
    found = scan_file(argv[i]);
    if (found) {
      printf("File %s is infected by the ILOVEYOU virus!\n", argv[i]);
    } else {
      printf("File %s is clean.\n", argv[i]);
    }
  }

  return 0;
}