//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_SIGS 1024
#define MAX_SIG_LEN 1024

struct signature {
  char *name;
  char *pattern;
  int len;
};

struct signature signatures[MAX_SIGS];
int num_signatures = 0;

int load_signatures(char *filename) {
  FILE *fp;
  char line[MAX_SIG_LEN];
  char *name, *pattern;

  fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("fopen");
    return -1;
  }

  while (fgets(line, MAX_SIG_LEN, fp) != NULL) {
    if (line[0] == '#') {
      continue;
    }

    name = strtok(line, ":");
    pattern = strtok(NULL, ":");
    if (name == NULL || pattern == NULL) {
      fprintf(stderr, "Invalid signature line: %s", line);
      continue;
    }

    signatures[num_signatures].name = strdup(name);
    signatures[num_signatures].pattern = strdup(pattern);
    signatures[num_signatures].len = strlen(pattern);
    num_signatures++;
    if (num_signatures >= MAX_SIGS) {
      fprintf(stderr, "Too many signatures (max %d)", MAX_SIGS);
      break;
    }
  }

  fclose(fp);

  return 0;
}

int scan_file(char *filename) {
  struct stat st;
  FILE *fp;
  char *buffer;
  int i, j;

  if (stat(filename, &st) != 0) {
    perror("stat");
    return -1;
  }

  fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("fopen");
    return -1;
  }

  buffer = malloc(st.st_size);
  if (buffer == NULL) {
    perror("malloc");
    fclose(fp);
    return -1;
  }

  if (fread(buffer, 1, st.st_size, fp) != st.st_size) {
    perror("fread");
    fclose(fp);
    free(buffer);
    return -1;
  }

  fclose(fp);

  for (i = 0; i < num_signatures; i++) {
    for (j = 0; j < st.st_size - signatures[i].len; j++) {
      if (memcmp(buffer + j, signatures[i].pattern, signatures[i].len) == 0) {
        printf("Found signature '%s' at offset %d in file %s", signatures[i].name, j, filename);
      }
    }
  }

  free(buffer);

  return 0;
}

int main(int argc, char **argv) {
  int i;

  if (argc < 3) {
    fprintf(stderr, "Usage: %s <signature file> <file1> <file2> ...", argv[0]);
    return -1;
  }

  if (load_signatures(argv[1]) != 0) {
    return -1;
  }

  for (i = 2; i < argc; i++) {
    if (scan_file(argv[i]) != 0) {
      return -1;
    }
  }

  return 0;
}