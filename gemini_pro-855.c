//GEMINI-pro DATASET v1.0 Category: File handling ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the file buffer
#define BUFFER_SIZE 1024

// Define the maximum number of lines in the file
#define MAX_LINES 1000

// Define the maximum length of a line in the file
#define MAX_LINE_LENGTH 1024

// Define the file name
#define FILE_NAME "test.txt"

// Declare the file pointer
FILE *fp;

// Declare the file buffer
char buffer[BUFFER_SIZE];

// Declare the array of lines
char *lines[MAX_LINES];

// Declare the number of lines in the file
int num_lines = 0;

// Function to read the file into the buffer
void read_file() {
  // Open the file in read mode
  fp = fopen(FILE_NAME, "r");

  // Check if the file was opened successfully
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  // Read the file into the buffer
  while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
    // Add the line to the array of lines
    lines[num_lines++] = strdup(buffer);
  }

  // Close the file
  fclose(fp);
}

// Function to write the buffer to the file
void write_file() {
  // Open the file in write mode
  fp = fopen(FILE_NAME, "w");

  // Check if the file was opened successfully
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  // Write the buffer to the file
  for (int i = 0; i < num_lines; i++) {
    fputs(lines[i], fp);
  }

  // Close the file
  fclose(fp);
}

// Function to print the file
void print_file() {
  // Open the file in read mode
  fp = fopen(FILE_NAME, "r");

  // Check if the file was opened successfully
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  // Print the file
  while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
    printf("%s", buffer);
  }

  // Close the file
  fclose(fp);
}

// Function to main
int main() {
  // Read the file into the buffer
  read_file();

  // Print the file
  print_file();

  // Write the buffer to the file
  write_file();

  // Free the memory allocated for the lines
  for (int i = 0; i < num_lines; i++) {
    free(lines[i]);
  }

  return 0;
}