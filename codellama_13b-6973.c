//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: active
// Fractal Generation in C

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 100

typedef struct {
  double real;
  double imag;
} Complex;

// Function to generate a fractal image
void generate_fractal(Complex z[WIDTH][HEIGHT]) {
  int x, y, iter;
  double real, imag;
  Complex c;

  for (x = 0; x < WIDTH; x++) {
    for (y = 0; y < HEIGHT; y++) {
      real = (double)x / WIDTH * 3.5 - 2.5;
      imag = (double)y / HEIGHT * 2.0 - 1.0;
      c.real = real;
      c.imag = imag;
      iter = 0;
      while (iter < MAX_ITER && c.real * c.real + c.imag * c.imag < 4.0) {
        double temp = c.real * c.real - c.imag * c.imag + real;
        c.imag = 2.0 * c.real * c.imag + imag;
        c.real = temp;
        iter++;
      }
      z[x][y].real = real;
      z[x][y].imag = imag;
    }
  }
}

// Function to display the fractal image
void display_fractal(Complex z[WIDTH][HEIGHT]) {
  int x, y;
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      if (z[x][y].real * z[x][y].real + z[x][y].imag * z[x][y].imag < 4.0) {
        printf("*");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  Complex z[WIDTH][HEIGHT];
  generate_fractal(z);
  display_fractal(z);
  return 0;
}