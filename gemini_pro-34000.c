//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the file system structure
typedef struct {
  char name[32];
  int size;
  time_t date;
} File;

// Define the file system
File files[100];

// Initialize the file system
void init_filesystem() {
  for (int i = 0; i < 100; i++) {
    sprintf(files[i].name, "file%d", i);
    files[i].size = rand() % 1000;
    files[i].date = time(NULL);
  }
}

// List the files in the file system
void list_files() {
  printf("Files:\n");
  for (int i = 0; i < 100; i++) {
    printf("  %s (%d bytes, %s)\n", files[i].name, files[i].size, ctime(&files[i].date));
  }
}

// Create a new file in the file system
void create_file() {
  char name[32];
  int size;
  time_t date;

  printf("Enter the name of the new file: ");
  scanf("%s", name);

  printf("Enter the size of the new file (in bytes): ");
  scanf("%d", &size);

  date = time(NULL);

  for (int i = 0; i < 100; i++) {
    if (strcmp(files[i].name, name) == 0) {
      printf("Error: File already exists.\n");
      return;
    }
  }

  for (int i = 0; i < 100; i++) {
    if (files[i].name[0] == '\0') {
      strcpy(files[i].name, name);
      files[i].size = size;
      files[i].date = date;
      printf("File created successfully.\n");
      return;
    }
  }

  printf("Error: File system is full.\n");
}

// Delete a file from the file system
void delete_file() {
  char name[32];

  printf("Enter the name of the file to delete: ");
  scanf("%s", name);

  for (int i = 0; i < 100; i++) {
    if (strcmp(files[i].name, name) == 0) {
      files[i].name[0] = '\0';
      files[i].size = 0;
      files[i].date = 0;
      printf("File deleted successfully.\n");
      return;
    }
  }

  printf("Error: File not found.\n");
}

// Main function
int main() {
  // Initialize the file system
  init_filesystem();

  // List the files in the file system
  list_files();

  // Create a new file in the file system
  create_file();

  // List the files in the file system
  list_files();

  // Delete a file from the file system
  delete_file();

  // List the files in the file system
  list_files();

  return 0;
}