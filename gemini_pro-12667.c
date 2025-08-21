//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LEN 1024

static void process_line(char *line) {
  int i, j, k;
  char c;

  i = 0;
  while (line[i] != '\0') {
    if (line[i] == '<') {
      j = i + 1;
      while (line[j] != '>' && line[j] != '\0') {
        j++;
      }
      if (line[j] == '>') {
        k = j + 1;
        while (line[k] != '\0') {
          line[i++] = line[k++];
        }
        line[i] = '\0';
      }
    }
    i++;
  }

  i = 0;
  while (line[i] != '\0') {
    if (line[i] == ' ') {
      j = i + 1;
      while (line[j] == ' ' && line[j] != '\0') {
        j++;
      }
      if (line[j] != '\0') {
        k = j;
        while (line[k] != '\0') {
          line[i++] = line[k++];
        }
        line[i] = '\0';
      }
    }
    i++;
  }

  i = 0;
  while (line[i] != '\0') {
    if (line[i] == '\n') {
      j = i + 1;
      while (line[j] == '\n' && line[j] != '\0') {
        j++;
      }
      if (line[j] != '\0') {
        k = j;
        while (line[k] != '\0') {
          line[i++] = line[k++];
        }
        line[i] = '\0';
      }
    }
    i++;
  }

  i = 0;
  while (line[i] != '\0') {
    if (line[i] == '\t') {
      j = i + 1;
      while (line[j] == '\t' && line[j] != '\0') {
        j++;
      }
      if (line[j] != '\0') {
        k = j;
        while (line[k] != '\0') {
          line[i++] = line[k++];
        }
        line[i] = '\0';
      }
    }
    i++;
  }

  i = 0;
  while (line[i] != '\0') {
    if (line[i] == '&') {
      j = i + 1;
      while (line[j] != ';' && line[j] != '\0') {
        j++;
      }
      if (line[j] == ';') {
        k = j + 1;
        while (line[k] != '\0') {
          line[i++] = line[k++];
        }
        line[i] = '\0';
      }
    }
    i++;
  }
}

static void process_file(char *filename) {
  FILE *fp;
  char line[MAX_LINE_LEN];

  fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("fopen");
    return;
  }

  while (fgets(line, MAX_LINE_LEN, fp) != NULL) {
    process_line(line);
    printf("%s", line);
  }

  fclose(fp);
}

int main(int argc, char *argv[]) {
  int i;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename> ...\n", argv[0]);
    return 1;
  }

  for (i = 1; i < argc; i++) {
    process_file(argv[i]);
  }

  return 0;
}