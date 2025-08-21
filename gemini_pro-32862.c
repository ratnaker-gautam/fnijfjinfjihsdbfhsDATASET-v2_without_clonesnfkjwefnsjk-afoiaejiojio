//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants representing the love interests
#define YOUR_NAME "My Beloved"
#define MY_NAME "Your Adorer"

// Function to calculate the distance between two points
double distance(double x1, double y1, double x2, double y2) {
  return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to calculate the angle between two lines
double angle(double x1, double y1, double x2, double y2, double x3, double y3) {
  double dot = (x2 - x1) * (x3 - x1) + (y2 - y1) * (y3 - y1);
  double det = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
  return atan2(det, dot);
}

// Main function
int main() {
  // Declare variables
  double x1, x2, y1, y2, x3, y3;

  // Prompt the user to enter the coordinates of the points
  printf("My dearest %s,\n", YOUR_NAME);
  printf("Let us explore the romantic geometry of our love.\n");
  printf("Please enter the x-coordinate of the first point (your heart): ");
  scanf("%lf", &x1);
  printf("And the y-coordinate: ");
  scanf("%lf", &y1);
  printf("Now, the x-coordinate of the second point (my heart): ");
  scanf("%lf", &x2);
  printf("And the y-coordinate: ");
  scanf("%lf", &y2);
  printf("Finally, the x-coordinate of the reference point (our destination): ");
  scanf("%lf", &x3);
  printf("And the y-coordinate: ");
  scanf("%lf", &y3);

  // Calculate the distance between our hearts
  double distance_between_hearts = distance(x1, y1, x2, y2);
  printf("\nMy heart flutters with joy to know that the distance between our hearts is: %.2lf units.\n", distance_between_hearts);

  // Calculate the angle between the line connecting our hearts and the line to our destination
  double angle_to_destination = angle(x1, y1, x2, y2, x3, y3);
  if (angle_to_destination > 0) {
    printf("The angle between the path of our love and the path to our destination is: %.2lf degrees.\n", angle_to_destination);
    printf("We must navigate this angle if we are to reach our destiny together.\n");
  } else {
    printf("Our hearts are already aligned with our destination.\n");
    printf("The path to our future is clear and direct.\n");
  }

  return 0;
}