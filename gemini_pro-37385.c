//GEMINI-pro DATASET v1.0 Category: QR code reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to decode QR code
int decodeQRCode(char *qrCode, int size) {
  int i, j, k, l;

  // Initialize a matrix to store the decoded data
  int matrix[size][size];

  // Initialize the matrix with -1
  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      matrix[i][j] = -1;
    }
  }

  // Iterate over the QR code and decode the data
  k = 0;
  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      if (qrCode[k] == '0') {
        matrix[i][j] = 0;
      } else if (qrCode[k] == '1') {
        matrix[i][j] = 1;
      } else {
        // Invalid QR code
        return -1;
      }
      k++;
    }
  }

  // Calculate the mean and standard deviation of each row and column
  double mean[size], stddev[size];
  for (i = 0; i < size; i++) {
    // Calculate the mean of the row
    mean[i] = 0;
    for (j = 0; j < size; j++) {
      mean[i] += matrix[i][j];
    }
    mean[i] /= size;

    // Calculate the standard deviation of the row
    stddev[i] = 0;
    for (j = 0; j < size; j++) {
      stddev[i] += pow(matrix[i][j] - mean[i], 2);
    }
    stddev[i] = sqrt(stddev[i] / size);
  }

  // Find the most likely orientation of the QR code
  int orientation = 0;
  double max_mean = 0;
  for (i = 0; i < 4; i++) {
    // Calculate the mean of the rotated matrix
    double rotated_mean = 0;
    for (j = 0; j < size; j++) {
      for (k = 0; k < size; k++) {
        rotated_mean += matrix[(j + i) % size][k];
      }
    }
    rotated_mean /= size * size;

    // If the mean of the rotated matrix is greater than the maximum mean,
    // update the orientation and the maximum mean
    if (rotated_mean > max_mean) {
      orientation = i;
      max_mean = rotated_mean;
    }
  }

  // Rotate the matrix to the most likely orientation
  int rotated_matrix[size][size];
  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      rotated_matrix[i][j] = matrix[(j + orientation) % size][i];
    }
  }

  // Decode the data from the rotated matrix
  char decoded_data[size * size + 1];
  k = 0;
  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      if (rotated_matrix[i][j] == 0) {
        decoded_data[k] = '0';
      } else if (rotated_matrix[i][j] == 1) {
        decoded_data[k] = '1';
      }
      k++;
    }
  }
  decoded_data[k] = '\0';

  // Print the decoded data
  printf("%s\n", decoded_data);

  return 0;
}

// Main function
int main() {
  // Read the QR code from a file
  FILE *fp = fopen("qr_code.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return -1;
  }

  // Get the size of the QR code
  int size;
  fscanf(fp, "%d", &size);

  // Read the QR code data
  char qrCode[size * size + 1];
  fscanf(fp, "%s", qrCode);

  fclose(fp);

  // Decode the QR code
  int status = decodeQRCode(qrCode, size);
  if (status == -1) {
    printf("Invalid QR code\n");
    return -1;
  }

  return 0;
}