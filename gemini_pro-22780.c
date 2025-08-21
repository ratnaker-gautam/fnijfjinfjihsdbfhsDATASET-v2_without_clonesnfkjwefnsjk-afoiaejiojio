//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  unsigned char *data;
  size_t size;
} buffer_t;

static buffer_t *buffer_new(size_t size) {
  buffer_t *buf = malloc(sizeof(buffer_t));
  if (!buf) return NULL;
  buf->data = malloc(size);
  if (!buf->data) {
    free(buf);
    return NULL;
  }
  buf->size = size;
  return buf;
}

static void buffer_free(buffer_t *buf) {
  if (!buf) return;
  free(buf->data);
  free(buf);
}

static int buffer_append(buffer_t *buf, const void *data, size_t size) {
  if (!buf || !data) return -1;
  if (buf->size < buf->size + size) {
    unsigned char *new_data = realloc(buf->data, buf->size + size);
    if (!new_data) return -1;
    buf->data = new_data;
    buf->size += size;
  }
  memcpy(buf->data + buf->size - size, data, size);
  return 0;
}

static int compress(buffer_t *in, buffer_t *out) {
  if (!in || !out) return -1;
  size_t in_pos = 0, out_pos = 0;
  unsigned char prev = 0;
  unsigned char count = 0;
  while (in_pos < in->size) {
    unsigned char curr = in->data[in_pos++];
    if (curr == prev) {
      count++;
    } else {
      if (count > 0) {
        if (buffer_append(out, &prev, 1) != 0) return -1;
        if (buffer_append(out, &count, 1) != 0) return -1;
      }
      prev = curr;
      count = 1;
    }
  }
  if (count > 0) {
    if (buffer_append(out, &prev, 1) != 0) return -1;
    if (buffer_append(out, &count, 1) != 0) return -1;
  }
  return 0;
}

static int decompress(buffer_t *in, buffer_t *out) {
  if (!in || !out) return -1;
  size_t in_pos = 0, out_pos = 0;
  while (in_pos < in->size) {
    unsigned char curr = in->data[in_pos++];
    unsigned char count = in->data[in_pos++];
    for (int i = 0; i < count; i++) {
      if (buffer_append(out, &curr, 1) != 0) return -1;
    }
  }
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 3) {
    printf("Usage: %s <input file> <output file>\n", argv[0]);
    return -1;
  }

  FILE *in_file = fopen(argv[1], "rb");
  if (!in_file) {
    printf("Error: Could not open input file '%s'.\n", argv[1]);
    return -1;
  }

  fseek(in_file, 0, SEEK_END);
  size_t in_size = ftell(in_file);
  rewind(in_file);

  buffer_t *in_buf = buffer_new(in_size);
  if (!in_buf) {
    printf("Error: Could not allocate memory for input buffer.\n");
    fclose(in_file);
    return -1;
  }

  if (fread(in_buf->data, 1, in_size, in_file) != in_size) {
    printf("Error: Could not read input file.\n");
    fclose(in_file);
    buffer_free(in_buf);
    return -1;
  }

  fclose(in_file);

  buffer_t *out_buf = buffer_new(in_size);
  if (!out_buf) {
    printf("Error: Could not allocate memory for output buffer.\n");
    buffer_free(in_buf);
    return -1;
  }

  if (compress(in_buf, out_buf) != 0) {
    printf("Error: Could not compress data.\n");
    buffer_free(in_buf);
    buffer_free(out_buf);
    return -1;
  }

  FILE *out_file = fopen(argv[2], "wb");
  if (!out_file) {
    printf("Error: Could not open output file '%s'.\n", argv[2]);
    buffer_free(in_buf);
    buffer_free(out_buf);
    return -1;
  }

  if (fwrite(out_buf->data, 1, out_buf->size, out_file) != out_buf->size) {
    printf("Error: Could not write output file.\n");
    fclose(out_file);
    buffer_free(in_buf);
    buffer_free(out_buf);
    return -1;
  }

  fclose(out_file);

  buffer_free(in_buf);
  buffer_free(out_buf);

  printf("Data compressed and saved to '%s'.\n", argv[2]);

  return 0;
}