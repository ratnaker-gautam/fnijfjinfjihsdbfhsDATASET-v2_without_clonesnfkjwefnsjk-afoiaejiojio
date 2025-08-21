//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: ultraprecise
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <math.h>

    // Define the compression algorithm
    void compress(char* input, char* output) {
      int i, j, k;
      char* input_ptr = input;
      char* output_ptr = output;
      int input_length = strlen(input);
      int output_length = 0;

      // Iterate through the input string
      for (i = 0; i < input_length; i++) {
        // Check if the current character is a repeating character
        if (input_ptr[i] == input_ptr[i + 1]) {
          // If it is, start a new sequence
          *output_ptr = input_ptr[i];
          output_ptr++;
          output_length++;
          j = i + 1;
          k = 1;

          // Iterate through the remaining characters
          while (j < input_length && input_ptr[j] == input_ptr[i]) {
            k++;
            j++;
          }

          // Write the number of repetitions to the output
          while (k > 0) {
            *output_ptr = '0' + k % 10;
            output_ptr++;
            output_length++;
            k /= 10;
          }

          // Update the input pointer
          i = j - 1;
        } else {
          // If it is not, just copy it to the output
          *output_ptr = input_ptr[i];
          output_ptr++;
          output_length++;
        }
      }

      // Terminate the output string
      *output_ptr = '\0';
    }

    // Define the decompression algorithm
    void decompress(char* input, char* output) {
      int i, j;
      char* input_ptr = input;
      char* output_ptr = output;
      int input_length = strlen(input);
      int output_length = 0;

      // Iterate through the input string
      for (i = 0; i < input_length; i++) {
        // Check if the current character is a digit
        if (input_ptr[i] >= '0' && input_ptr[i] <= '9') {
          // If it is, parse the number of repetitions
          int repetitions = 0;
          j = i;
          while (input_ptr[j] >= '0' && input_ptr[j] <= '9') {
            repetitions = repetitions * 10 + input_ptr[j] - '0';
            j++;
          }

          // Write the repeated character to the output
          for (int k = 0; k < repetitions; k++) {
            *output_ptr = input_ptr[i];
            output_ptr++;
            output_length++;
          }

          // Update the input pointer
          i = j - 1;
        } else {
          // If it is not, just copy it to the output
          *output_ptr = input_ptr[i];
          output_ptr++;
          output_length++;
        }
      }

      // Terminate the output string
      *output_ptr = '\0';
    }

    // Test the compression and decompression algorithms
    int main() {
      char input[] = "aaabbbccccccdddddddd";
      char output[100];

      compress(input, output);
      printf("Compressed: %s\n", output);

      decompress(output, input);
      printf("Decompressed: %s\n", input);

      return 0;
    }