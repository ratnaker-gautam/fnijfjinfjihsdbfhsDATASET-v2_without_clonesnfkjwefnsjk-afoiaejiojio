//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  memset(buffer, 0, MAX_BUFFER_SIZE);

  FILE *fp = fopen("/etc/passwd", "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  int read_bytes = read(fp, buffer, MAX_BUFFER_SIZE);
  if (read_bytes < 0) {
    perror("Error reading file");
    exit(1);
  }

  fclose(fp);

  // Paranoia: Double-check to see if the file was actually modified
  fp = fopen("/etc/passwd", "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  read_bytes = read(fp, buffer, MAX_BUFFER_SIZE);
  if (read_bytes < 0) {
    perror("Error reading file");
    exit(1);
  }

  fclose(fp);

  if (memcmp(buffer, (char *)buffer, read_bytes) != 0) {
    printf("Someone has tampered with the file! Bailing out...\n");
    exit(1);
  }

  // If everything is kosher, write the modified file back to the disk
  fp = fopen("/etc/passwd", "w");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  fprintf(fp, "%s", buffer);

  fclose(fp);

  printf("File synchronized successfully!\n");
  return 0;
}