//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
  FILE *fp;
  char line[MAX_LINE_LENGTH];
  char *token;
  int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    token = strtok(line, " ");
    while (token != NULL) {
      i = atoi(token);
      j = atoi(strtok(NULL, " "));
      k = atoi(strtok(NULL, " "));
      l = atoi(strtok(NULL, " "));
      m = atoi(strtok(NULL, " "));
      n = atoi(strtok(NULL, " "));
      o = atoi(strtok(NULL, " "));
      p = atoi(strtok(NULL, " "));
      q = atoi(strtok(NULL, " "));
      r = atoi(strtok(NULL, " "));
      s = atoi(strtok(NULL, " "));
      t = atoi(strtok(NULL, " "));
      u = atoi(strtok(NULL, " "));
      v = atoi(strtok(NULL, " "));
      w = atoi(strtok(NULL, " "));
      x = atoi(strtok(NULL, " "));
      y = atoi(strtok(NULL, " "));
      z = atoi(strtok(NULL, " "));

      printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
             i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z);

      token = strtok(NULL, " ");
    }
  }

  fclose(fp);

  return EXIT_SUCCESS;
}