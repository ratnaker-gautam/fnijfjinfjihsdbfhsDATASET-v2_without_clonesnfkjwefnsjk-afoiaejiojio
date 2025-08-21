//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *data;
  int size;
} String;

String *new_string(char *data, int size) {
  String *str = malloc(sizeof(String));
  str->data = data;
  str->size = size;
  return str;
}

void free_string(String *str) {
  free(str->data);
  free(str);
}

String *compress(String *str) {
  int i, j, k;
  char *data, *compressed;
  data = str->data;
  compressed = malloc(str->size);
  k = 0;
  for (i = 0; i < str->size; i++) {
    for (j = i + 1; j < str->size; j++) {
      if (data[i] == data[j] && data[i] != ' ') {
        compressed[k++] = data[i];
        compressed[k++] = j - i;
        i = j;
        break;
      }
    }
    if (j == str->size) {
      compressed[k++] = data[i];
      compressed[k++] = 1;
    }
  }
  return new_string(compressed, k);
}

String *decompress(String *str) {
  int i, j, k;
  char *data, *decompressed;
  data = str->data;
  decompressed = malloc(str->size * 2);
  k = 0;
  for (i = 0; i < str->size; i += 2) {
    for (j = 0; j < data[i + 1]; j++) {
      decompressed[k++] = data[i];
    }
  }
  return new_string(decompressed, k);
}

int main() {
  String *str, *compressed, *decompressed;
  char *data = "Hello, world!";
  str = new_string(data, strlen(data));
  compressed = compress(str);
  decompressed = decompress(compressed);
  printf("Original: %s\n", str->data);
  printf("Compressed: %s\n", compressed->data);
  printf("Decompressed: %s\n", decompressed->data);
  free_string(str);
  free_string(compressed);
  free_string(decompressed);
  return 0;
}