//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *data;
  size_t size;
  size_t capacity;
} Buffer;

void buffer_init(Buffer *buffer) {
  buffer->data = NULL;
  buffer->size = 0;
  buffer->capacity = 0;
}

void buffer_free(Buffer *buffer) {
  free(buffer->data);
  buffer_init(buffer);
}

int buffer_append(Buffer *buffer, const char *data, size_t size) {
  if (buffer->size + size > buffer->capacity) {
    size_t new_capacity = buffer->capacity * 2;
    if (new_capacity == 0) {
      new_capacity = 1024;
    }
    char *new_data = realloc(buffer->data, new_capacity);
    if (new_data == NULL) {
      return -1;
    }
    buffer->data = new_data;
    buffer->capacity = new_capacity;
  }
  memcpy(buffer->data + buffer->size, data, size);
  buffer->size += size;
  return 0;
}

int buffer_read_line(Buffer *buffer, char **line, size_t *line_len) {
  char *eol = memchr(buffer->data, '\n', buffer->size);
  if (eol == NULL) {
    return -1;
  }
  *line = buffer->data;
  *line_len = eol - buffer->data;
  buffer->data = eol + 1;
  buffer->size -= *line_len + 1;
  return 0;
}

typedef struct {
  Buffer buffer;
  FILE *file;
  char *line;
  size_t line_len;
  int line_num;
  int error;
} CSVReader;

void csv_reader_init(CSVReader *reader, FILE *file) {
  buffer_init(&reader->buffer);
  reader->file = file;
  reader->line = NULL;
  reader->line_len = 0;
  reader->line_num = 0;
  reader->error = 0;
}

void csv_reader_free(CSVReader *reader) {
  buffer_free(&reader->buffer);
  free(reader->line);
  reader->line = NULL;
  reader->line_len = 0;
  reader->line_num = 0;
  reader->error = 0;
}

int csv_reader_read_line(CSVReader *reader) {
  if (reader->error) {
    return -1;
  }
  if (reader->line != NULL) {
    free(reader->line);
    reader->line = NULL;
    reader->line_len = 0;
  }
  int result = buffer_read_line(&reader->buffer, &reader->line, &reader->line_len);
  if (result == 0) {
    ++reader->line_num;
  } else if (result == -1 && feof(reader->file)) {
    result = 0;
  } else {
    reader->error = 1;
  }
  return result;
}

int csv_reader_get_field(CSVReader *reader, int field_num, char **field, size_t *field_len) {
  if (reader->error) {
    return -1;
  }
  if (field_num < 0 || field_num >= reader->line_len) {
    return -1;
  }
  char *start = reader->line;
  char *end = start;
  for (int i = 0; i < field_num; ++i) {
    end = memchr(end, ',', reader->line_len - (end - start));
    if (end == NULL) {
      *field = start;
      *field_len = reader->line_len - (start - reader->line);
      return 0;
    }
    ++end;
  }
  *field = start;
  *field_len = end - start - 1;
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <csv file>\n", argv[0]);
    return 1;
  }
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening file: %s\n", argv[1]);
    return 1;
  }
  CSVReader reader;
  csv_reader_init(&reader, file);
  while (csv_reader_read_line(&reader) == 0) {
    for (int i = 0; i < reader.line_len; ++i) {
      char *field;
      size_t field_len;
      if (csv_reader_get_field(&reader, i, &field, &field_len) == 0) {
        printf("%.*s\t", field_len, field);
      } else {
        printf("\t");
      }
    }
    printf("\n");
  }
  csv_reader_free(&reader);
  fclose(file);
  return 0;
}