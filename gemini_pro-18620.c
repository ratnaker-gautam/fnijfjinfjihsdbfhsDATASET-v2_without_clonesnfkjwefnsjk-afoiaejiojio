//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846

int main(int argc, char *argv[])
{
  if (argc != 4)
  {
    printf("Usage: %s <input_file> <output_file> <window_size>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *input_file = fopen(argv[1], "r");
  if (input_file == NULL)
  {
    perror("Error opening input file");
    return EXIT_FAILURE;
  }

  FILE *output_file = fopen(argv[2], "w");
  if (output_file == NULL)
  {
    perror("Error opening output file");
    return EXIT_FAILURE;
  }

  int window_size = atoi(argv[3]);
  if (window_size <= 0)
  {
    printf("Window size must be greater than 0\n");
    return EXIT_FAILURE;
  }

  int half_window_size = window_size / 2;

  double *input_buffer = malloc(window_size * sizeof(double));
  if (input_buffer == NULL)
  {
    perror("Error allocating memory for input buffer");
    return EXIT_FAILURE;
  }

  double *output_buffer = malloc(window_size * sizeof(double));
  if (output_buffer == NULL)
  {
    perror("Error allocating memory for output buffer");
    return EXIT_FAILURE;
  }

  int input_index = 0;
  int output_index = 0;

  while (fscanf(input_file, "%lf", &input_buffer[input_index]) == 1)
  {
    input_index++;

    if (input_index >= window_size)
    {
      for (int i = 0; i < window_size; i++)
      {
        double window = 0.5 * (1 + cos(2 * PI * i / (window_size - 1)));
        output_buffer[i] += window * input_buffer[i - half_window_size];
      }

      fprintf(output_file, "%lf\n", output_buffer[output_index]);
      output_index++;

      for (int i = 0; i < half_window_size; i++)
      {
        input_buffer[i] = input_buffer[i + half_window_size];
      }

      input_index -= half_window_size;
    }
  }

  fclose(input_file);
  fclose(output_file);

  free(input_buffer);
  free(output_buffer);

  return EXIT_SUCCESS;
}