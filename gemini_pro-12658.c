//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct {
  uint8_t *data;
  size_t size;
  size_t capacity;
} buffer_t;

buffer_t *buffer_new(void) {
  buffer_t *buf = malloc(sizeof(buffer_t));
  if (!buf)
    return NULL;

  buf->data = malloc(1024);
  if (!buf->data) {
    free(buf);
    return NULL;
  }

  buf->size = 0;
  buf->capacity = 1024;

  return buf;
}

void buffer_free(buffer_t *buf) {
  if (!buf)
    return;

  free(buf->data);
  free(buf);
}

int buffer_append(buffer_t *buf, const void *data, size_t size) {
  if (!buf || !data || size == 0)
    return -1;

  if (buf->size + size > buf->capacity) {
    size_t new_capacity = buf->capacity * 2;
    if (new_capacity < buf->size + size)
      new_capacity = buf->size + size;

    void *new_data = realloc(buf->data, new_capacity);
    if (!new_data)
      return -1;

    buf->data = new_data;
    buf->capacity = new_capacity;
  }

  memcpy(buf->data + buf->size, data, size);
  buf->size += size;

  return 0;
}

int buffer_compress(buffer_t *buf) {
  if (!buf)
    return -1;

  uint8_t *in = buf->data;
  size_t in_size = buf->size;

  uint8_t *out = malloc(in_size);
  if (!out)
    return -1;

  size_t out_size = 0;

  uint8_t prev = 0;
  uint8_t count = 0;

  for (size_t i = 0; i < in_size; i++) {
    uint8_t c = in[i];

    if (c == prev) {
      count++;
    } else {
      if (count > 0) {
        out[out_size++] = count;
        out[out_size++] = prev;
      }

      prev = c;
      count = 1;
    }
  }

  if (count > 0) {
    out[out_size++] = count;
    out[out_size++] = prev;
  }

  free(buf->data);
  buf->data = out;
  buf->size = out_size;

  return 0;
}

int buffer_decompress(buffer_t *buf) {
  if (!buf)
    return -1;

  uint8_t *in = buf->data;
  size_t in_size = buf->size;

  uint8_t *out = malloc(in_size * 2);
  if (!out)
    return -1;

  size_t out_size = 0;

  for (size_t i = 0; i < in_size;) {
    uint8_t count = in[i++];
    uint8_t c = in[i++];

    for (size_t j = 0; j < count; j++) {
      out[out_size++] = c;
    }
  }

  free(buf->data);
  buf->data = out;
  buf->size = out_size;

  return 0;
}

int main(void) {
  buffer_t *buf = buffer_new();
  if (!buf)
    return -1;

  char *data = "Hello, world!";
  size_t size = strlen(data);

  if (buffer_append(buf, data, size) != 0)
    return -1;

  if (buffer_compress(buf) != 0)
    return -1;

  printf("Compressed data:\n");
  for (size_t i = 0; i < buf->size; i++) {
    printf("%02X ", buf->data[i]);
  }
  printf("\n");

  if (buffer_decompress(buf) != 0)
    return -1;

  printf("Decompressed data:\n");
  for (size_t i = 0; i < buf->size; i++) {
    printf("%c", buf->data[i]);
  }
  printf("\n");

  buffer_free(buf);

  return 0;
}