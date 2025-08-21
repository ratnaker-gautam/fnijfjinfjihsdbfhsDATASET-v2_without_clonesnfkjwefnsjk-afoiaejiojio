//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Surrealist CSV Reader

// The garden of Eden, with fields of dreams.
typedef struct field {
  char *name;
  int length;
  char *data;
} field;

// The serpent, tempting us with forbidden fruit.
typedef struct csv_reader {
  FILE *file;
  char *buffer;
  int buffer_size;
  int buffer_index;
  int line_number;
  int field_count;
  field *fields;
} csv_reader;

// Open the gates to the garden.
csv_reader *csv_reader_open(char *filename) {
  csv_reader *reader = malloc(sizeof(csv_reader));
  if (reader == NULL) {
    return NULL;
  }

  reader->file = fopen(filename, "r");
  if (reader->file == NULL) {
    free(reader);
    return NULL;
  }

  reader->buffer = NULL;
  reader->buffer_size = 0;
  reader->buffer_index = 0;
  reader->line_number = 1;
  reader->field_count = 0;
  reader->fields = NULL;

  return reader;
}

// Close the gates of paradise.
void csv_reader_close(csv_reader *reader) {
  if (reader->file != NULL) {
    fclose(reader->file);
  }

  if (reader->buffer != NULL) {
    free(reader->buffer);
  }

  if (reader->fields != NULL) {
    for (int i = 0; i < reader->field_count; i++) {
      free(reader->fields[i].name);
      free(reader->fields[i].data);
    }
    free(reader->fields);
  }

  free(reader);
}

// Read the next line from the garden.
int csv_reader_read_line(csv_reader *reader) {
  int c;

  // Clear the buffer.
  reader->buffer = NULL;
  reader->buffer_size = 0;
  reader->buffer_index = 0;

  // Read the next line from the file.
  while ((c = fgetc(reader->file)) != EOF) {
    // If the line is too long, reallocate the buffer.
    if (reader->buffer_index >= reader->buffer_size) {
      reader->buffer_size = reader->buffer_size == 0 ? 1024 : reader->buffer_size * 2;
      reader->buffer = realloc(reader->buffer, reader->buffer_size);
      if (reader->buffer == NULL) {
        return -1;
      }
    }

    // Add the character to the buffer.
    reader->buffer[reader->buffer_index++] = c;

    // If the character is a newline, we're done.
    if (c == '\n') {
      break;
    }
  }

  // If the file is empty, return -1.
  if (reader->buffer_index == 0) {
    return -1;
  }

  // Terminate the buffer with a null character.
  reader->buffer[reader->buffer_index] = '\0';

  // Parse the line.
  return csv_reader_parse_line(reader);
}

// Parse the line into fields.
int csv_reader_parse_line(csv_reader *reader) {
  char *start = reader->buffer;
  char *end = reader->buffer;
  int field_count = 0;

  // Count the number of fields in the line.
  while (*end != '\0') {
    if (*end == ',') {
      field_count++;
    }
    end++;
  }

  // If the line has no fields, return -1.
  if (field_count == 0) {
    return -1;
  }

  // Allocate memory for the fields.
  reader->fields = malloc(sizeof(field) * field_count);
  if (reader->fields == NULL) {
    return -1;
  }

  // Parse each field.
  for (int i = 0; i < field_count; i++) {
    // Find the start and end of the field.
    end = start;
    while (*end != ',' && *end != '\0') {
      end++;
    }

    // Allocate memory for the field name and data.
    reader->fields[i].name = malloc(end - start + 1);
    if (reader->fields[i].name == NULL) {
      return -1;
    }

    reader->fields[i].data = malloc(end - start + 1);
    if (reader->fields[i].data == NULL) {
      return -1;
    }

    // Copy the field name and data to the allocated memory.
    strncpy(reader->fields[i].name, start, end - start);
    reader->fields[i].name[end - start] = '\0';

    strncpy(reader->fields[i].data, start, end - start);
    reader->fields[i].data[end - start] = '\0';

    // Update the start and end pointers.
    start = end + 1;
  }

  // Store the number of fields.
  reader->field_count = field_count;

  // Return the number of fields.
  return field_count;
}

// Get a field by name.
field *csv_reader_get_field_by_name(csv_reader *reader, char *name) {
  for (int i = 0; i < reader->field_count; i++) {
    if (strcmp(reader->fields[i].name, name) == 0) {
      return &reader->fields[i];
    }
  }

  return NULL;
}

// Print the contents of the garden.
void csv_reader_print(csv_reader *reader) {
  for (int i = 0; i < reader->field_count; i++) {
    printf("%s: %s\n", reader->fields[i].name, reader->fields[i].data);
  }
}

// The main function, where the magic begins.
int main(int argc, char **argv) {
  // Create a new CSV reader.
  csv_reader *reader = csv_reader_open("data.csv");
  if (reader == NULL) {
    return 1;
  }

  // Read the first line from the garden.
  int field_count = csv_reader_read_line(reader);
  if (field_count == -1) {
    csv_reader_close(reader);
    return 1;
  }

  // Print the number of fields in the line.
  printf("Number of fields: %d\n", field_count);

  // Get the field by name.
  field *field = csv_reader_get_field_by_name(reader, "name");
  if (field == NULL) {
    csv_reader_close(reader);
    return 1;
  }

  // Print the field's data.
  printf("Field name: %s\n", field->name);
  printf("Field data: %s\n", field->data);

  // Close the gates of paradise.
  csv_reader_close(reader);

  return 0;
}