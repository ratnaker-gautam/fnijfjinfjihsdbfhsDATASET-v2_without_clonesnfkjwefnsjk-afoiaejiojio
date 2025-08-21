//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define QR_VERSION 1
#define QR_SIZE (4 * QR_VERSION + 17)
#define QR_DATA_SIZE (QR_SIZE * QR_SIZE)

int main() {
  // Create a QR code matrix.
  int qr_matrix[QR_DATA_SIZE];
  for (int i = 0; i < QR_DATA_SIZE; i++) {
    qr_matrix[i] = 0;
  }

  // Set the finder patterns.
  for (int i = 0; i < 7; i++) {
    qr_matrix[i] = 1;
    qr_matrix[i + 7] = 1;
    qr_matrix[i + 14] = 1;
    qr_matrix[i + 21] = 1;
    qr_matrix[i + 28] = 1;
    qr_matrix[QR_SIZE - 1 - i] = 1;
    qr_matrix[QR_SIZE - 8 - i] = 1;
    qr_matrix[QR_SIZE - 15 - i] = 1;
    qr_matrix[QR_SIZE - 22 - i] = 1;
    qr_matrix[QR_SIZE - 29 - i] = 1;
  }
  for (int i = 0; i < 8; i++) {
    qr_matrix[i * QR_SIZE] = 1;
    qr_matrix[i * QR_SIZE + 6] = 1;
    qr_matrix[(QR_SIZE - 1 - i) * QR_SIZE] = 1;
    qr_matrix[(QR_SIZE - 1 - i) * QR_SIZE + 6] = 1;
  }

  // Set the alignment patterns.
  int alignment_patterns[] = {6, 18, 22, 28, 34, 46, 58, 64, 74};
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      if (i == 4 || j == 4) {
        continue;
      }
      qr_matrix[alignment_patterns[i] * QR_SIZE + alignment_patterns[j]] = 1;
    }
  }

  // Set the timing patterns.
  for (int i = 8; i < QR_SIZE - 8; i++) {
    if (i % 2 == 0) {
      qr_matrix[i * QR_SIZE + 6] = 1;
      qr_matrix[6 * QR_SIZE + i] = 1;
    }
  }

  // Set the data area.
  for (int i = 0; i < QR_DATA_SIZE; i++) {
    if (qr_matrix[i] == 1) {
      continue;
    }
    qr_matrix[i] = (i % 2 == 0) ? 0 : 1;
  }

  // Print the QR code matrix.
  for (int i = 0; i < QR_SIZE; i++) {
    for (int j = 0; j < QR_SIZE; j++) {
      printf("%d", qr_matrix[i * QR_SIZE + j]);
    }
    printf("\n");
  }

  return 0;
}