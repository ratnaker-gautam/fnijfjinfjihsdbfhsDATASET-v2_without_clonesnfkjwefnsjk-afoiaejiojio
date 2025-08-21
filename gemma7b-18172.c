//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

void compress(FILE *fp) {
  int i, j, k, count = 0, prev = -1, freq[MAX] = {0};
  unsigned char buf[MAX], out[MAX];

  rewind(fp);
  while ((i = fread(buf, 1, MAX, fp)) > 0) {
    for (j = 0; j < i; j++) {
      freq[buf[j]]++;
    }
  }

  k = 0;
  for (i = 0; i < MAX; i++) {
    if (freq[i] > prev) {
      prev = freq[i];
      out[k++] = i;
    }
  }

  rewind(fp);
  while ((i = fread(buf, 1, MAX, fp)) > 0) {
    for (j = 0; j < i; j++) {
      if (buf[j] == out[k]) {
        count++;
      } else {
        fprintf(fp, "%c", out[k]);
        k++;
        count = 1;
      }
    }
    fprintf(fp, "\n");
  }

  fprintf(fp, "Total bytes saved: %d\n", count);
}

int main() {
  FILE *fp;

  fp = fopen("test.txt", "r");
  compress(fp);
  fclose(fp);

  return 0;
}