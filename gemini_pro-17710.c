//GEMINI-pro DATASET v1.0 Category: QR code reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define ROWS 6
#define COLS 6

// Function to print the QR code
void printQRCode(int qrCode[][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", qrCode[i][j]);
    }
    printf("\n");
  }
}

// Function to read the QR code
int readQRCode(int qrCode[][COLS]) {
  int value = 0;
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (qrCode[i][j] == 1) {
        value += pow(2, ROWS * COLS - (i + 1) * COLS - (j + 1));
      }
    }
  }
  return value;
}

// Main function
int main() {
  // Define the QR code
  int qrCode[ROWS][COLS] = {
    {1, 0, 0, 0, 0, 1},
    {0, 1, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 0},
    {1, 0, 0, 0, 0, 1}
  };

  // Print the QR code
  printQRCode(qrCode);

  // Read the QR code
  int value = readQRCode(qrCode);

  // Print the value
  printf("The value of the QR code is: %d\n", value);

  return 0;
}