//Code Llama-13B DATASET v1.0 Category: File handling ; Style: Dennis Ritchie
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <unistd.h>

  int main(int argc, char *argv[]) {
    char *file_name = argv[1];
    FILE *fp;
    char *buffer;
    size_t bytes_read;
    size_t bytes_written;

    if (argc != 2) {
      printf("Usage: %s <file_name>\n", argv[0]);
      return 1;
    }

    fp = fopen(file_name, "r");
    if (fp == NULL) {
      perror("Error opening file");
      return 1;
    }

    buffer = malloc(1024);
    if (buffer == NULL) {
      perror("Error allocating memory");
      fclose(fp);
      return 1;
    }

    bytes_read = fread(buffer, 1, 1024, fp);
    if (bytes_read == 0) {
      perror("Error reading from file");
      free(buffer);
      fclose(fp);
      return 1;
    }

    printf("Read %zu bytes from file\n", bytes_read);

    bytes_written = fwrite(buffer, 1, bytes_read, stdout);
    if (bytes_written != bytes_read) {
      perror("Error writing to stdout");
      free(buffer);
      fclose(fp);
      return 1;
    }

    printf("Wrote %zu bytes to stdout\n", bytes_written);

    free(buffer);
    fclose(fp);

    return 0;
  }