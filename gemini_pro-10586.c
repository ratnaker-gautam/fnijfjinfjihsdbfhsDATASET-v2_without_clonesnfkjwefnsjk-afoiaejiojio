//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum file size
#define MAX_FILE_SIZE 1024 * 1024 * 10

// Define the maximum number of files
#define MAX_FILES 100

// Define the structure of a file
typedef struct {
  char name[256];
  int size;
  char data[MAX_FILE_SIZE];
} file_t;

// Define the array of files
file_t files[MAX_FILES];

// Define the current file index
int current_file_index = 0;

// Define the current file size
int current_file_size = 0;

// Define the current file data
char current_file_data[MAX_FILE_SIZE];

// Define the function to open a file
int open_file(char *filename) {
  // Open the file
  FILE *file = fopen(filename, "rb");

  // Check if the file was opened successfully
  if (file == NULL) {
    return -1;
  }

  // Get the file size
  fseek(file, 0, SEEK_END);
  int file_size = ftell(file);
  fseek(file, 0, SEEK_SET);

  // Check if the file size is too large
  if (file_size > MAX_FILE_SIZE) {
    fclose(file);
    return -1;
  }

  // Read the file data
  fread(current_file_data, 1, file_size, file);

  // Close the file
  fclose(file);

  // Set the current file index
  current_file_index = 0;

  // Set the current file size
  current_file_size = file_size;

  // Set the current file name
  strcpy(files[current_file_index].name, filename);

  // Set the current file data
  memcpy(files[current_file_index].data, current_file_data, file_size);

  // Increment the current file index
  current_file_index++;

  return 0;
}

// Define the function to read a file
int read_file(int index) {
  // Check if the index is valid
  if (index < 0 || index >= current_file_index) {
    return -1;
  }

  // Set the current file index
  current_file_index = index;

  // Set the current file size
  current_file_size = files[index].size;

  // Set the current file data
  memcpy(current_file_data, files[index].data, current_file_size);

  return 0;
}

// Define the function to write a file
int write_file(char *filename) {
  // Open the file
  FILE *file = fopen(filename, "wb");

  // Check if the file was opened successfully
  if (file == NULL) {
    return -1;
  }

  // Write the file data
  fwrite(current_file_data, 1, current_file_size, file);

  // Close the file
  fclose(file);

  return 0;
}

// Define the function to delete a file
int delete_file(int index) {
  // Check if the index is valid
  if (index < 0 || index >= current_file_index) {
    return -1;
  }

  // Move the files after the deleted file one position back
  for (int i = index + 1; i < current_file_index; i++) {
    memcpy(&files[i - 1], &files[i], sizeof(file_t));
  }

  // Decrement the current file index
  current_file_index--;

  return 0;
}

// Define the function to list files
int list_files() {
  // Print the header
  printf("Files:\n");

  // Print the files
  for (int i = 0; i < current_file_index; i++) {
    printf("%d. %s (%d bytes)\n", i + 1, files[i].name, files[i].size);
  }

  return 0;
}

// Define the main function
int main() {
  // Open the first file
  if (open_file("file1.txt") != 0) {
    printf("Error opening file1.txt\n");
    return -1;
  }

  // Read the second file
  if (read_file(1) != 0) {
    printf("Error reading file2.txt\n");
    return -1;
  }

  // Write the second file
  if (write_file("file3.txt") != 0) {
    printf("Error writing file3.txt\n");
    return -1;
  }

  // Delete the second file
  if (delete_file(1) != 0) {
    printf("Error deleting file2.txt\n");
    return -1;
  }

  // List the files
  if (list_files() != 0) {
    printf("Error listing files\n");
    return -1;
  }

  return 0;
}