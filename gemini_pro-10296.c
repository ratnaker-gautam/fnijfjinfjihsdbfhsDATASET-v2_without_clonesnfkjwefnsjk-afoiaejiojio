//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Define a function to calculate the error
  double error(double x, double y) {
    return fabs(x - y);
  }

  // Define a function to integrate a function
  double integrate(double (*f)(double), double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0;
    for (int i = 0; i < n; i++) {
      sum += f(a + i * h) * h;
    }
    return sum;
  }

  // Define a function to calculate the derivative of a function
  double derivative(double (*f)(double), double x, double h) {
    return (f(x + h) - f(x)) / h;
  }

  // Define a function to solve a differential equation
  double solve_ode(double (*f)(double, double), double y0, double x0, double xf, int n) {
    double h = (xf - x0) / n;
    double y = y0;
    for (int i = 0; i < n; i++) {
      y += h * f(x0 + i * h, y);
    }
    return y;
  }

  // Define a function to calculate the root of a function
  double root(double (*f)(double), double x0, double x1, double tol) {
    double x = x0;
    while (fabs(f(x)) > tol) {
      x = x - f(x) / derivative(f, x, 1e-6);
    }
    return x;
  }

  // Define a function to calculate the area of a circle
  double area_circle(double r) {
    return M_PI * r * r;
  }

  // Define a function to calculate the volume of a sphere
  double volume_sphere(double r) {
    return (4.0 / 3.0) * M_PI * r * r * r;
  }

  // Define a function to calculate the surface area of a sphere
  double surface_area_sphere(double r) {
    return 4.0 * M_PI * r * r;
  }

  // Test the error function
  printf("Error: %f\n", error(1.0, 2.0));

  // Test the integrate function
  printf("Integral: %f\n", integrate(sin, 0.0, 1.0, 100));

  // Test the derivative function
  printf("Derivative: %f\n", derivative(sin, 0.0, 1e-6));

  // Test the solve_ode function
  printf("Solution to ODE: %f\n", solve_ode(sin, 0.0, 0.0, 1.0, 100));

  // Test the root function
  printf("Root: %f\n", root(sin, 0.0, 1.0, 1e-6));

  // Test the area_circle function
  printf("Area of circle: %f\n", area_circle(1.0));

  // Test the volume_sphere function
  printf("Volume of sphere: %f\n", volume_sphere(1.0));

  // Test the surface_area_sphere function
  printf("Surface area of sphere: %f\n", surface_area_sphere(1.0));

  return 0;
}