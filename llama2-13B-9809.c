//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: excited
#include <stdio.h>
#include <string.h>

#define MAX_LEN 1024

// ECCENTRIC COMPRESSION ALGORITHM
void eccentricCompression(char* str) {
  int i, j, k, l;
  char c, d, e, f;
  int len = strlen(str);

  // STEP 1: REVERSE THE STRING
  for (i = 0; i < len; i++) {
    c = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = c;
  }

  // STEP 2: SWAP ADJACENT CHARACTERS
  for (i = 0; i < len - 1; i++) {
    j = i + 1;
    k = j + 1;
    l = k + 1;
    d = str[i];
    e = str[j];
    f = str[k];
    str[i] = e;
    str[j] = f;
    str[k] = d;
  }

  // STEP 3: REPLACE REPEATING CHARACTERS
  for (i = 0; i < len; i++) {
    c = str[i];
    if (c == str[i + 1]) {
      str[i] = '*';
      str[i + 1] = c;
    }
  }

  // STEP 4: REMOVE ALL '*'
  for (i = 0; i < len; i++) {
    if (str[i] == '*') {
      str[i] = '\0';
    }
  }

  // PRINT THE COMPRESSED STRING
  printf("Eccentric Compression: %s\n", str);
}

int main() {
  char str[] = "Hello, world! How are you today?";
  eccentricCompression(str);
  return 0;
}