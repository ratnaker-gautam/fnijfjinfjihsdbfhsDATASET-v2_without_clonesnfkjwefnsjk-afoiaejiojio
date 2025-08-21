//GEMINI-pro DATASET v1.0 Category: File handling ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of characters per line in the input file.
#define MAX_LINE_LENGTH 1024

// Define the maximum number of lines in the input file.
#define MAX_LINES 1000

// Declare the input file pointer.
FILE *inputFile;

// Declare the output file pointer.
FILE *outputFile;

// Declare the array of lines read from the input file.
char lines[MAX_LINES][MAX_LINE_LENGTH];

// Declare the number of lines read from the input file.
int numLines;

// Read the input file into the array of lines.
void readFile() {
  // Open the input file for reading.
  inputFile = fopen("input.txt", "r");

  // Check if the input file was opened successfully.
  if (inputFile == NULL) {
    printf("Error opening input file.\n");
    exit(1);
  }

  // Read the lines from the input file.
  numLines = 0;
  while (fgets(lines[numLines], MAX_LINE_LENGTH, inputFile) != NULL) {
    numLines++;
  }

  // Close the input file.
  fclose(inputFile);
}

// Write the array of lines to the output file.
void writeFile() {
  // Open the output file for writing.
  outputFile = fopen("output.txt", "w");

  // Check if the output file was opened successfully.
  if (outputFile == NULL) {
    printf("Error opening output file.\n");
    exit(1);
  }

  // Write the lines to the output file.
  for (int i = 0; i < numLines; i++) {
    fprintf(outputFile, "%s", lines[i]);
  }

  // Close the output file.
  fclose(outputFile);
}

// Reverse the order of the lines in the array.
void reverseLines() {
  // Create a temporary array to store the reversed lines.
  char reversedLines[MAX_LINES][MAX_LINE_LENGTH];

  // Reverse the order of the lines.
  for (int i = 0; i < numLines; i++) {
    strcpy(reversedLines[numLines - i - 1], lines[i]);
  }

  // Copy the reversed lines back to the original array.
  for (int i = 0; i < numLines; i++) {
    strcpy(lines[i], reversedLines[i]);
  }
}

// Main function.
int main() {
  // Read the input file.
  readFile();

  // Reverse the order of the lines.
  reverseLines();

  // Write the output file.
  writeFile();

  return 0;
}