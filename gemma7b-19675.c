//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

typedef struct FILE_SYNC_STRUCT {
  FILE *file;
  char buffer[BUFFER_SIZE];
  int read_ptr;
  int write_ptr;
  int file_size;
} FILE_SYNC_STRUCT;

FILE_SYNC_STRUCT file_sync_init(char *filename) {
  FILE_SYNC_STRUCT sync;
  sync.file = fopen(filename, "r+b");
  sync.read_ptr = 0;
  sync.write_ptr = 0;
  sync.file_size = 0;

  return sync;
}

void file_sync_write(FILE_SYNC_STRUCT *sync, char *data, int data_size) {
  int remaining_space = BUFFER_SIZE - sync->write_ptr;

  if (remaining_space < data_size) {
    sync->file_size += BUFFER_SIZE;
    rewind(sync->file);
    sync->read_ptr = 0;
    sync->write_ptr = 0;
  }

  memcpy(sync->buffer + sync->write_ptr, data, data_size);
  sync->write_ptr += data_size;

  fflush(sync->file);
}

void file_sync_read(FILE_SYNC_STRUCT *sync, char *data, int data_size) {
  int available_data = sync->read_ptr - sync->write_ptr;

  if (available_data < data_size) {
    sync->file_size += BUFFER_SIZE;
    rewind(sync->file);
    sync->read_ptr = 0;
    sync->write_ptr = 0;
  }

  memcpy(data, sync->buffer + sync->read_ptr, data_size);
  sync->read_ptr += data_size;

  fflush(sync->file);
}

int main() {
  FILE_SYNC_STRUCT sync = file_sync_init("test.txt");

  char data[] = "Hello, world!";
  file_sync_write(&sync, data, sizeof(data));

  char buffer[BUFFER_SIZE];
  file_sync_read(&sync, buffer, sizeof(buffer));

  printf("%s", buffer);

  fclose(sync.file);

  return 0;
}