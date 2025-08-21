//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *data;
  size_t size;
} Buffer;

Buffer *read_file(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    return NULL;
  }

  fseek(fp, 0, SEEK_END);
  size_t size = ftell(fp);
  rewind(fp);

  Buffer *buffer = malloc(sizeof(Buffer));
  if (buffer == NULL) {
    fclose(fp);
    return NULL;
  }

  buffer->data = malloc(size);
  if (buffer->data == NULL) {
    fclose(fp);
    free(buffer);
    return NULL;
  }

  buffer->size = fread(buffer->data, 1, size, fp);
  fclose(fp);

  return buffer;
}

void free_buffer(Buffer *buffer) {
  if (buffer != NULL) {
    free(buffer->data);
    free(buffer);
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s filename\n", argv[0]);
    return EXIT_FAILURE;
  }

  Buffer *buffer = read_file(argv[1]);
  if (buffer == NULL) {
    printf("Error reading file: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  printf("%s", buffer->data);

  free_buffer(buffer);

  return EXIT_SUCCESS;
}