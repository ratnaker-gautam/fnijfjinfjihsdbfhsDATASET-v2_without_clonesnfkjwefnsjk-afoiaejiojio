//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a 2D array to store the QR code
  int qrCode[WIDTH][HEIGHT];

  // Initialize the QR code to all 0s
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      qrCode[i][j] = 0;
    }
  }

  // Place the finder patterns
  for (int i = 0; i < 7; i++) {
    qrCode[i][i] = 1;
    qrCode[i][WIDTH - 1 - i] = 1;
    qrCode[HEIGHT - 1 - i][i] = 1;
    qrCode[HEIGHT - 1 - i][WIDTH - 1 - i] = 1;
  }

  // Place the alignment patterns
  for (int i = 6; i < 15; i += 4) {
    for (int j = 6; j < 15; j += 4) {
      qrCode[i][j] = 1;
      qrCode[i][j + 1] = 1;
      qrCode[i + 1][j] = 1;
      qrCode[i + 1][j + 1] = 1;
    }
  }

  // Place the timing patterns
  for (int i = 8; i < WIDTH - 8; i++) {
    qrCode[i][6] = 1;
    qrCode[6][i] = 1;
  }

  // Place the dark module
  qrCode[HEIGHT - 8][8] = 1;

  // Place the version information
  int version = 1;
  for (int i = 0; i < 6; i++) {
    qrCode[HEIGHT - 11 + i][0] = (version >> i) & 1;
    qrCode[0][i] = (version >> i) & 1;
  }

  // Place the data
  char *data = "Hello, world!";
  int dataLength = strlen(data);
  int dataIndex = 0;
  for (int i = 1; i < WIDTH - 1; i++) {
    for (int j = 1; j < HEIGHT - 1; j++) {
      if (dataIndex < dataLength) {
        qrCode[i][j] = data[dataIndex] == '1' ? 1 : 0;
        dataIndex++;
      }
    }
  }

  // Add some noise
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (rand() % 100 < 10) {
        qrCode[i][j] = !qrCode[i][j];
      }
    }
  }

  // Print the QR code
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%s", qrCode[i][j] ? "##" : "  ");
    }
    printf("\n");
  }

  return 0;
}