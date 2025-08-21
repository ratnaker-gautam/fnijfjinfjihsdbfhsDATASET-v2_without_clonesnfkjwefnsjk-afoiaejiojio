//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Define the movie rating system parameters
#define MIN_RATING 0.0
#define MAX_RATING 10.0
#define NUM_RATINGS 5

// Define the movie rating system function
double movieRatingSystem(double ratings[]) {
  // Check if the input ratings are valid
  for (int i = 0; i < NUM_RATINGS; i++) {
    if (ratings[i] < MIN_RATING || ratings[i] > MAX_RATING) {
      printf("Error: Invalid rating %f\n", ratings[i]);
      return -1.0;
    }
  }

  // Calculate the average rating
  double avgRating = 0.0;
  for (int i = 0; i < NUM_RATINGS; i++) {
    avgRating += ratings[i];
  }
  avgRating /= NUM_RATINGS;

  // Calculate the standard deviation of the ratings
  double stdDev = 0.0;
  for (int i = 0; i < NUM_RATINGS; i++) {
    stdDev += pow(ratings[i] - avgRating, 2);
  }
  stdDev /= NUM_RATINGS;
  stdDev = sqrt(stdDev);

  // Calculate the final movie rating
  double movieRating = avgRating + (stdDev * 0.5);

  // Return the final movie rating
  return movieRating;
}

// Main function
int main() {
  // Define the input ratings
  double ratings[] = {7.5, 8.0, 9.0, 8.5, 9.5};

  // Calculate the movie rating
  double movieRating = movieRatingSystem(ratings);

  // Print the movie rating
  printf("Movie rating: %f\n", movieRating);

  return 0;
}