//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define QR_VERSION 1
#define QR_SIZE 21
#define QR_MARGIN 4

#define QR_MODE_NUMERIC 1
#define QR_MODE_ALPHA_NUMERIC 2
#define QR_MODE_BYTE 4
#define QR_MODE_KANJI 8

typedef struct {
  int version;
  int size;
  int margin;
  int mode;
  char *data;
  int length;
} qr_code_t;

void qr_code_init(qr_code_t *qr, int version, int size, int margin, int mode, char *data, int length) {
  qr->version = version;
  qr->size = size;
  qr->margin = margin;
  qr->mode = mode;
  qr->data = data;
  qr->length = length;
}

void qr_code_free(qr_code_t *qr) {
  free(qr->data);
}

void qr_code_print(qr_code_t *qr) {
  for (int y = 0; y < qr->size + 2 * qr->margin; y++) {
    for (int x = 0; x < qr->size + 2 * qr->margin; x++) {
      if (y < qr->margin || y >= qr->size + qr->margin || x < qr->margin || x >= qr->size + qr->margin) {
        printf(" ");
      } else {
        printf("%c", qr->data[y * qr->size + x]);
      }
    }
    printf("\n");
  }
}

int main() {
  qr_code_t qr;
  qr_code_init(&qr, QR_VERSION, QR_SIZE, QR_MARGIN, QR_MODE_NUMERIC, "1234567890", 10);
  qr_code_print(&qr);
  qr_code_free(&qr);
  return 0;
}