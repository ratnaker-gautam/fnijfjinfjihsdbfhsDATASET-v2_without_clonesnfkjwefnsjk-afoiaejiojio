//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
const int MAX_FILE_SIZE = 1024; // 1 KB
const int MAX_BUFFER_SIZE = 512; // 512 bytes

// Function to read a file line by line
void readFile(const char* filename) {
  FILE* file = fopen(filename, "r");
  char buffer[MAX_BUFFER_SIZE];
  int bytesRead;

  while ((bytesRead = fread(buffer, 1, MAX_BUFFER_SIZE, file)) > 0) {
    printf("%s", buffer);
  }

  fclose(file);
}

// Function to write a file line by line
void writeFile(const char* filename) {
  FILE* file = fopen(filename, "w");
  char buffer[MAX_BUFFER_SIZE];
  int bytesWritten;

  while (1) {
    printf("Enter a line: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);
    bytesWritten = fwrite(buffer, 1, strlen(buffer), file);

    if (bytesWritten <= 0) {
      break;
    }
  }

  fclose(file);
}

int main() {
  srand(time(NULL)); // seed the random number generator

  // Generate a random file name
  char filename[256];
  for (int i = 0; i < 256; i++) {
    filename[i] = 'a' + (rand() % 26);
  }

  // Read the file line by line
  readFile(filename);

  // Write a new file line by line
  writeFile(filename);

  return 0;
}