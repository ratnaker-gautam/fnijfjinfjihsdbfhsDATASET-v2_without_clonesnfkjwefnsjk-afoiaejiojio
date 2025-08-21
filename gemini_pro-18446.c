//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: relaxed
// Mandelbrot set generator in C.
//
// This program generates a Mandelbrot set fractal. The Mandelbrot set is a
// set of complex numbers for which the corresponding Julia set is connected
// and does not "explode" to infinity.
//
// The program uses the following algorithm to generate the Mandelbrot set:
//
// 1. Create a complex number c.
// 2. Create a complex number z = 0.
// 3. For each iteration, do the following:
//    a. Set z = z^2 + c.
//    b. If the absolute value of z is greater than 2, then c is not in the
//       Mandelbrot set.
// 4. If c is in the Mandelbrot set, then output a pixel at the corresponding
//    location on the screen.
//
// The program uses the following parameters to control the generation of the
// Mandelbrot set:
//
// * **width**: The width of the output image in pixels.
// * **height**: The height of the output image in pixels.
// * **xmin**: The minimum real value of c.
// * **xmax**: The maximum real value of c.
// * **ymin**: The minimum imaginary value of c.
// * **ymax**: The maximum imaginary value of c.
// * **maxiter**: The maximum number of iterations to perform for each value of c.
//
// The program uses the following functions to generate the Mandelbrot set:
//
// * **mandelbrot**: This function generates the Mandelbrot set for the given
//   parameters.
// * **output_image**: This function outputs the Mandelbrot set to an image file.
//
// The program uses the following data structures to store the Mandelbrot set:
//
// * **image_data**: This array stores the pixel data for the Mandelbrot set.
// * **image_width**: This variable stores the width of the Mandelbrot set image.
// * **image_height**: This variable stores the height of the Mandelbrot set image.
//
// The program uses the following libraries to generate the Mandelbrot set:
//
// * **math.h**: This library provides the mathematical functions used to
//   generate the Mandelbrot set.
// * **stdio.h**: This library provides the functions used to output the
//   Mandelbrot set to an image file.

#include <math.h>
#include <stdio.h>

// The maximum number of iterations to perform for each value of c.
#define MAXITER 1000

// The width of the output image in pixels.
#define WIDTH 800

// The height of the output image in pixels.
#define HEIGHT 600

// The minimum real value of c.
#define XMIN -2.0

// The maximum real value of c.
#define XMAX 1.0

// The minimum imaginary value of c.
#define YMIN -1.2

// The maximum imaginary value of c.
#define YMAX 1.2

// The array that stores the pixel data for the Mandelbrot set.
unsigned char image_data[WIDTH * HEIGHT];

// The width of the Mandelbrot set image.
int image_width = WIDTH;

// The height of the Mandelbrot set image.
int image_height = HEIGHT;

// The function that generates the Mandelbrot set.
void mandelbrot(double xmin, double xmax, double ymin, double ymax,
               int maxiter, unsigned char *image_data, int image_width,
               int image_height)
{
  int x, y;
  double dx, dy;

  dx = (xmax - xmin) / image_width;
  dy = (ymax - ymin) / image_height;

  for (y = 0; y < image_height; y++)
  {
    for (x = 0; x < image_width; x++)
    {
      double cx, cy, zx, zy;
      int iter;

      cx = xmin + x * dx;
      cy = ymin + y * dy;

      zx = 0.0;
      zy = 0.0;

      iter = 0;

      while (iter < maxiter && (zx * zx + zy * zy) < 4.0)
      {
        double tmp;

        tmp = zx * zx - zy * zy + cx;
        zy = 2.0 * zx * zy + cy;
        zx = tmp;

        iter++;
      }

      if (iter == maxiter)
      {
        image_data[y * image_width + x] = 0;
      }
      else
      {
        image_data[y * image_width + x] = 255 - (iter * 255 / maxiter);
      }
    }
  }
}

// The function that outputs the Mandelbrot set to an image file.
void output_image(unsigned char *image_data, int image_width, int image_height,
                  char *filename)
{
  FILE *fp;
  int x, y;

  fp = fopen(filename, "wb");

  fprintf(fp, "P5\n%d %d\n255\n", image_width, image_height);

  for (y = 0; y < image_height; y++)
  {
    for (x = 0; x < image_width; x++)
    {
      fputc(image_data[y * image_width + x], fp);
    }
  }

  fclose(fp);
}

// The main function.
int main(int argc, char **argv)
{
  mandelbrot(XMIN, XMAX, YMIN, YMAX, MAXITER, image_data, image_width,
             image_height);
  output_image(image_data, image_width, image_height, "mandelbrot.pgm");

  return 0;
}