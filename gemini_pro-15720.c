//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define QR_VERSION 1
#define QR_SIZE 21
#define QR_BORDER 4

typedef uint8_t qr_byte_t;

void qr_init(qr_byte_t *qr, int size) {
  memset(qr, 0, size * size);
  for (int i = 0; i < size; i++) {
    qr[i * size] = 1;
    qr[(size - 1) * size + i] = 1;
    qr[i * size + size - 1] = 1;
  }
}

void qr_set_finder_patterns(qr_byte_t *qr, int size) {
  int i, j;

  for (i = 0; i < 7; i++) {
    for (j = 0; j < 7; j++) {
      qr[(i + size / 2 - 3) * size + (j + size / 2 - 3)] = (i == 0 || i == 6 || j == 0 || j == 6) ? 1 : 0;
    }
  }
}

void qr_set_timing_patterns(qr_byte_t *qr, int size) {
  int i, j;

  for (i = 8; i < size - 8; i++) {
    if (i % 2 == 0) {
      qr[i * size + 6] = qr[(i + 1) * size + 6] = 1;
      qr[6 * size + i] = qr[6 * size + (i + 1)] = 1;
    }
  }
}

void qr_set_alignment_patterns(qr_byte_t *qr, int size) {
  int i, j;

  for (i = 0; i < size; i += 4) {
    for (j = 0; j < size; j += 4) {
      if (i != 6 && i != size - 7 && j != 6 && j != size - 7) {
        qr[(i + 2) * size + (j + 2)] = 1;
      }
    }
  }
}

void qr_set_data(qr_byte_t *qr, int size, const char *data, int len) {
  int i, j, k, l;

  for (i = size - 1; i >= 0; i--) {
    for (j = size - 1; j >= 0; j--) {
      if (qr[i * size + j]) {
        continue;
      }

      l = (i * size + j) % 8;
      k = ((i * size + j) / 8) << 2;

      if (k < len) {
        qr[i * size + j] = (data[k] >> l) & 1;
      } else if (k == len) {
        qr[i * size + j] = (data[k] >> l) & 1;
        break;
      }
    }
  }
}

void qr_print(qr_byte_t *qr, int size) {
  int i, j;

  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      printf("%c", qr[i * size + j] ? '#' : ' ');
    }
    printf("\n");
  }
}

int main(void) {
  qr_byte_t qr[QR_SIZE * QR_SIZE];
  char data[] = "Hello, world!";

  qr_init(qr, QR_SIZE);
  qr_set_finder_patterns(qr, QR_SIZE);
  qr_set_timing_patterns(qr, QR_SIZE);
  qr_set_alignment_patterns(qr, QR_SIZE);
  qr_set_data(qr, QR_SIZE, data, strlen(data));
  qr_print(qr, QR_SIZE);

  return 0;
}