//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files and the maximum file size
#define MAX_FILES 10
#define MAX_FILE_SIZE 100

// Define the file system structure
typedef struct {
  char name[20];
  int size;
  char data[MAX_FILE_SIZE];
} file;

// Define the file system
file files[MAX_FILES];

// Define the current directory
char current_directory[20] = "/";

// Function to print the file system
void print_file_system() {
  printf("Current directory: %s\n", current_directory);
  for (int i = 0; i < MAX_FILES; i++) {
    if (files[i].size > 0) {
      printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
  }
}

// Function to create a new file
void create_file(char *name, int size) {
  // Check if there is enough space in the file system
  if (size > MAX_FILE_SIZE) {
    printf("Error: File too large.\n");
    return;
  }

  // Check if the file already exists
  for (int i = 0; i < MAX_FILES; i++) {
    if (strcmp(files[i].name, name) == 0) {
      printf("Error: File already exists.\n");
      return;
    }
  }

  // Find an empty file slot
  for (int i = 0; i < MAX_FILES; i++) {
    if (files[i].size == 0) {
      // Create the new file
      strcpy(files[i].name, name);
      files[i].size = size;
      printf("File created: %s (%d bytes)\n", name, size);
      return;
    }
  }

  // No empty file slots found
  printf("Error: No more space in the file system.\n");
}

// Function to delete a file
void delete_file(char *name) {
  // Find the file
  for (int i = 0; i < MAX_FILES; i++) {
    if (strcmp(files[i].name, name) == 0) {
      // Delete the file
      files[i].size = 0;
      printf("File deleted: %s\n", name);
      return;
    }
  }

  // File not found
  printf("Error: File not found.\n");
}

// Function to change the current directory
void cd(char *directory) {
  // Check if the directory exists
  if (strcmp(directory, "..") == 0) {
    // Go up one directory
    char *last_slash = strrchr(current_directory, '/');
    if (last_slash != NULL) {
      *last_slash = '\0';
    }
  } else {
    // Go to the specified directory
    char new_directory[20];
    strcpy(new_directory, current_directory);
    strcat(new_directory, "/");
    strcat(new_directory, directory);
    strcpy(current_directory, new_directory);
  }

  // Print the new current directory
  printf("Current directory: %s\n", current_directory);
}

// Function to list the files in the current directory
void ls() {
  // Print the files in the current directory
  for (int i = 0; i < MAX_FILES; i++) {
    if (files[i].size > 0) {
      printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
  }
}

// Function to get the file size
int get_file_size(char *name) {
  // Find the file
  for (int i = 0; i < MAX_FILES; i++) {
    if (strcmp(files[i].name, name) == 0) {
      // Return the file size
      return files[i].size;
    }
  }

  // File not found
  return -1;
}

// Function to read from a file
void cat(char *name) {
  // Find the file
  for (int i = 0; i < MAX_FILES; i++) {
    if (strcmp(files[i].name, name) == 0) {
      // Print the file contents
      printf("%s", files[i].data);
      return;
    }
  }

  // File not found
  printf("Error: File not found.\n");
}

// Function to write to a file
void echo(char *name, char *data) {
  // Find the file
  for (int i = 0; i < MAX_FILES; i++) {
    if (strcmp(files[i].name, name) == 0) {
      // Write the data to the file
      strcpy(files[i].data, data);
      printf("File written: %s (%d bytes)\n", name, strlen(data));
      return;
    }
  }

  // File not found
  printf("Error: File not found.\n");
}

// Main function
int main() {
  // Print a welcome message
  printf("\nWelcome to the File System Simulator 2000!\n");

  // Create a few example files
  create_file("hello.txt", 12);
  strcpy(files[0].data, "Hello, world!");
  create_file("goodbye.txt", 15);
  strcpy(files[1].data, "Goodbye, world!");

  // Print the file system
  print_file_system();

  // Change the current directory
  cd("fun");

  // Create a new file
  create_file("jokes.txt", 100);

  // Write a joke to the file
  echo("jokes.txt", "Why did the scarecrow win an award? Because he was outstanding in his field!");

  // Read the joke from the file
  cat("jokes.txt");

  // Delete the file
  delete_file("jokes.txt");

  // List the files in the current directory
  ls();

  // Change the current directory
  cd("..");

  // Delete a file
  delete_file("goodbye.txt");

  // Print the file system
  print_file_system();

  // Exit the program
  printf("\nGoodbye!\n");
  return 0;
}