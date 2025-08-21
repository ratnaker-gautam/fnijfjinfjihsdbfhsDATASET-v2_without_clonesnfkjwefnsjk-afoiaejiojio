//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <pthread.h>

// Define the fractal parameters
#define WIDTH 1024
#define HEIGHT 1024
#define MAX_ITERATIONS 100

// Define the complex plane boundaries
#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.5
#define Y_MAX 1.5

// Define the colors for the fractal
#define COLOR_BLACK 0x000000
#define COLOR_WHITE 0xFFFFFF

// Create a struct to store the fractal data
typedef struct {
  int width;
  int height;
  int max_iterations;
  double x_min;
  double x_max;
  double y_min;
  double y_max;
  unsigned int *pixels;
} fractal_data;

// Create a mutex to protect the fractal data
pthread_mutex_t fractal_data_mutex = PTHREAD_MUTEX_INITIALIZER;

// Create a thread function to generate the fractal
void *fractal_generator(void *arg) {
  // Get the fractal data
  fractal_data *data = (fractal_data *)arg;

  // Iterate over each pixel in the fractal
  for (int y = 0; y < data->height; y++) {
    for (int x = 0; x < data->width; x++) {
      // Calculate the complex number for the pixel
      double cx = data->x_min + (data->x_max - data->x_min) * x / data->width;
      double cy = data->y_min + (data->y_max - data->y_min) * y / data->height;
      double complex c = cx + cy * I;

      // Iterate the complex number through the Mandelbrot set
      int iterations = 0;
      double complex z = 0;
      while (cabs(z) < 2 && iterations < data->max_iterations) {
        z = z * z + c;
        iterations++;
      }

      // Set the pixel color based on the number of iterations
      data->pixels[y * data->width + x] = iterations < data->max_iterations ? COLOR_BLACK : COLOR_WHITE;
    }
  }

  // Lock the fractal data
  pthread_mutex_lock(&fractal_data_mutex);

  // Update the fractal data
  data->pixels = realloc(data->pixels, data->width * data->height * sizeof(unsigned int));

  // Unlock the fractal data
  pthread_mutex_unlock(&fractal_data_mutex);

  return NULL;
}

// Create a function to generate the fractal
fractal_data *generate_fractal() {
  // Allocate memory for the fractal data
  fractal_data *data = malloc(sizeof(fractal_data));

  // Set the fractal parameters
  data->width = WIDTH;
  data->height = HEIGHT;
  data->max_iterations = MAX_ITERATIONS;
  data->x_min = X_MIN;
  data->x_max = X_MAX;
  data->y_min = Y_MIN;
  data->y_max = Y_MAX;

  // Allocate memory for the fractal pixels
  data->pixels = malloc(data->width * data->height * sizeof(unsigned int));

  // Create a thread to generate the fractal
  pthread_t thread;
  pthread_create(&thread, NULL, fractal_generator, data);

  // Wait for the thread to finish
  pthread_join(thread, NULL);

  return data;
}

// Create a function to write the fractal to a PPM file
void write_fractal_to_ppm(fractal_data *data, const char *filename) {
  // Open the PPM file
  FILE *file = fopen(filename, "wb");

  // Write the PPM header
  fprintf(file, "P6\n%d %d\n255\n", data->width, data->height);

  // Write the fractal pixels to the PPM file
  fwrite(data->pixels, data->width * data->height * sizeof(unsigned int), 1, file);

  // Close the PPM file
  fclose(file);
}

// Create a function to free the fractal data
void free_fractal_data(fractal_data *data) {
  // Free the fractal pixels
  free(data->pixels);

  // Free the fractal data
  free(data);
}

// Create a main function to generate and write the fractal
int main() {
  // Generate the fractal
  fractal_data *data = generate_fractal();

  // Write the fractal to a PPM file
  write_fractal_to_ppm(data, "fractal.ppm");

  // Free the fractal data
  free_fractal_data(data);

  return 0;
}