//Code Llama-13B DATASET v1.0 Category: Geometric algorithms ; Style: dynamic
int main() {
  // Define variables
  int n, i, j, k;
  float x, y, z;

  // Initialize variables
  n = 5;
  x = 0;
  y = 0;
  z = 0;

  // Create an array to store the coordinates
  float coords[n][3];

  // Generate random coordinates
  for (i = 0; i < n; i++) {
    coords[i][0] = rand() % 10;
    coords[i][1] = rand() % 10;
    coords[i][2] = rand() % 10;
  }

  // Sort the coordinates by x-value
  for (i = 0; i < n; i++) {
    for (j = 0; j < n - 1; j++) {
      if (coords[j][0] > coords[j + 1][0]) {
        for (k = 0; k < 3; k++) {
          x = coords[j][k];
          coords[j][k] = coords[j + 1][k];
          coords[j + 1][k] = x;
        }
      }
    }
  }

  // Find the maximum x-value
  x = coords[n - 1][0];

  // Find the minimum y-value
  y = coords[0][1];

  // Find the maximum z-value
  z = coords[n - 1][2];

  // Print the results
  printf("Maximum x-value: %f\n", x);
  printf("Minimum y-value: %f\n", y);
  printf("Maximum z-value: %f\n", z);

  return 0;
}