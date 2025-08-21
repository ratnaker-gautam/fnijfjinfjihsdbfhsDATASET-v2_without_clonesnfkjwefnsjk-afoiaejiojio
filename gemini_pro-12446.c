//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#define MAX_PATH_LENGTH 256

// Function to check if a file exists
int file_exists(const char *path) {
  struct stat buf;
  return (stat(path, &buf) == 0);
}

// Function to create a directory
int create_directory(const char *path) {
  return mkdir(path, 0755);
}

// Function to copy a file
int copy_file(const char *src, const char *dst) {
  FILE *source, *destination;
  char buffer[1024];
  int bytes_read, bytes_written;

  // Open the source file
  source = fopen(src, "rb");
  if (source == NULL) {
    perror("fopen");
    return -1;
  }

  // Open the destination file
  destination = fopen(dst, "wb");
  if (destination == NULL) {
    perror("fopen");
    fclose(source);
    return -1;
  }

  // Copy the file contents
  while ((bytes_read = fread(buffer, 1, sizeof(buffer), source)) > 0) {
    bytes_written = fwrite(buffer, 1, bytes_read, destination);
    if (bytes_written != bytes_read) {
      perror("fwrite");
      fclose(source);
      fclose(destination);
      return -1;
    }
  }

  // Close the files
  fclose(source);
  fclose(destination);

  return 0;
}

// Function to perform a backup
int backup_file(const char *src, const char *dst) {
  // Check if the destination directory exists
  if (!file_exists(dst)) {
    // Create the destination directory
    if (create_directory(dst) != 0) {
      perror("mkdir");
      return -1;
    }
  }

  // Get the current time
  time_t now = time(NULL);

  // Create a timestamped backup file name
  char backup_file_name[MAX_PATH_LENGTH];
  sprintf(backup_file_name, "%s/%s.%ld.bak", dst, src, now);

  // Copy the file to the backup file
  if (copy_file(src, backup_file_name) != 0) {
    perror("copy_file");
    return -1;
  }

  return 0;
}

int main(int argc, char **argv) {
  // Check if the command line arguments are valid
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <src> <dst>\n", argv[0]);
    return -1;
  }

  // Perform the backup
  if (backup_file(argv[1], argv[2]) != 0) {
    perror("backup_file");
    return -1;
  }

  return 0;
}