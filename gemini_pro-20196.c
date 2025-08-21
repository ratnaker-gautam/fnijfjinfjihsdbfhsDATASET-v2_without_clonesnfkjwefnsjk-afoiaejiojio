//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

struct csv_reader {
  int fd;
  char *buf;
  size_t buf_size;
  size_t buf_len;
  size_t line;
  size_t field;
};

struct csv_reader *csv_reader_init(const char *path) {
  struct csv_reader *reader = malloc(sizeof(struct csv_reader));
  if (reader == NULL) {
    return NULL;
  }

  reader->fd = open(path, O_RDONLY);
  if (reader->fd == -1) {
    free(reader);
    return NULL;
  }

  reader->buf = malloc(BUFSIZ);
  if (reader->buf == NULL) {
    close(reader->fd);
    free(reader);
    return NULL;
  }

  reader->buf_size = BUFSIZ;
  reader->buf_len = 0;
  reader->line = 1;
  reader->field = 0;

  return reader;
}

void csv_reader_free(struct csv_reader *reader) {
  close(reader->fd);
  free(reader->buf);
  free(reader);
}

int csv_reader_next(struct csv_reader *reader, char **field, size_t *len) {
  while (1) {
    if (reader->buf_len == 0) {
      ssize_t n = read(reader->fd, reader->buf, reader->buf_size);
      if (n == -1) {
        return -1;
      } else if (n == 0) {
        return 0;
      }
      reader->buf_len = n;
    }

    char *p = reader->buf;
    while (p < reader->buf + reader->buf_len) {
      if (*p == '\n') {
        *field = reader->buf;
        *len = p - reader->buf;
        reader->buf = p + 1;
        reader->buf_len -= *len + 1;
        reader->line++;
        reader->field = 0;
        return 1;
      } else if (*p == ',') {
        *field = reader->buf;
        *len = p - reader->buf;
        reader->buf = p + 1;
        reader->buf_len -= *len + 1;
        reader->field++;
        return 1;
      }
      p++;
    }

    memmove(reader->buf, reader->buf + reader->buf_len, reader->buf_size - reader->buf_len);
    reader->buf_len = reader->buf_size - reader->buf_len;
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <path>\n", argv[0]);
    return 1;
  }

  struct csv_reader *reader = csv_reader_init(argv[1]);
  if (reader == NULL) {
    fprintf(stderr, "Error: Cannot open file %s\n", argv[1]);
    return 1;
  }

  char *field;
  size_t len;
  while (csv_reader_next(reader, &field, &len)) {
    printf("%s\n", field);
  }

  csv_reader_free(reader);

  return 0;
}