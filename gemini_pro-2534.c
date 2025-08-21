//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A puzzling array of characters
char *puzzling_array = "A3bC2D1eF0gH9iJ8kL7mN6oP5qR4sT3uV2wX1yZ";

// A function to encrypt a file using the puzzling array
void encrypt_file(char *filename) {
  FILE *input_file, *output_file;

  // Open the input file
  input_file = fopen(filename, "rb");
  if (input_file == NULL) {
    printf("Error opening input file!\n");
    exit(1);
  }

  // Open the output file
  output_file = fopen("encrypted.txt", "wb");
  if (output_file == NULL) {
    printf("Error opening output file!\n");
    exit(1);
  }

  // Read the input file one byte at a time
  int byte;
  while ((byte = fgetc(input_file)) != EOF) {
    // Encrypt the byte using the puzzling array
    byte = puzzling_array[byte % strlen(puzzling_array)];

    // Write the encrypted byte to the output file
    fputc(byte, output_file);
  }

  // Close the input and output files
  fclose(input_file);
  fclose(output_file);
}

// A function to decrypt a file using the puzzling array
void decrypt_file(char *filename) {
  FILE *input_file, *output_file;

  // Open the input file
  input_file = fopen(filename, "rb");
  if (input_file == NULL) {
    printf("Error opening input file!\n");
    exit(1);
  }

  // Open the output file
  output_file = fopen("decrypted.txt", "wb");
  if (output_file == NULL) {
    printf("Error opening output file!\n");
    exit(1);
  }

  // Read the input file one byte at a time
  int byte;
  while ((byte = fgetc(input_file)) != EOF) {
    // Decrypt the byte using the puzzling array
    for (int i = 0; i < strlen(puzzling_array); i++) {
      if (puzzling_array[i] == byte) {
        byte = i;
        break;
      }
    }

    // Write the decrypted byte to the output file
    fputc(byte, output_file);
  }

  // Close the input and output files
  fclose(input_file);
  fclose(output_file);
}

// A function to print the puzzling array
void print_puzzling_array() {
  printf("The puzzling array is:\n");
  for (int i = 0; i < strlen(puzzling_array); i++) {
    printf("%c", puzzling_array[i]);
  }
  printf("\n");
}

// The main function
int main() {
  // Print the puzzling array
  print_puzzling_array();

  // Encrypt the file "input.txt"
  encrypt_file("input.txt");

  // Decrypt the file "encrypted.txt"
  decrypt_file("encrypted.txt");

  return 0;
}