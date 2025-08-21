//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QR_SIZE 21
#define QR_DATA_SIZE 177

static int qr_table[QR_SIZE][QR_SIZE];

static void qr_init() {
  for (int i = 0; i < QR_SIZE; i++) {
    for (int j = 0; j < QR_SIZE; j++) {
      qr_table[i][j] = 0;
    }
  }
}

static void qr_set(int x, int y, int v) {
  qr_table[y][x] = v;
}

static void qr_print() {
  for (int i = 0; i < QR_SIZE; i++) {
    for (int j = 0; j < QR_SIZE; j++) {
      printf("%c", qr_table[i][j] ? '█' : ' ');
    }
    printf("\n");
  }
}

static void qr_generate(const char *data) {
  int data_len = strlen(data);
  if (data_len > QR_DATA_SIZE) {
    printf("Data too long\n");
    return;
  }

  int x = 0;
  int y = 0;
  int dir = 1;
  int bit = 0;

  for (int i = 0; i < data_len; i++) {
    for (int j = 7; j >= 0; j--) {
      qr_set(x, y, (data[i] >> j) & 1);

      if (dir == 1) {
        x++;
      } else {
        y--;
      }

      if (x == QR_SIZE || y < 0 || qr_table[y][x] != 0) {
        if (dir == 1) {
          x--;
          y++;
          dir = -1;
        } else {
          x++;
          y--;
          dir = 1;
        }
      }
    }
  }

  qr_print();
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <data>\n", argv[0]);
    return 1;
  }

  qr_init();
  qr_generate(argv[1]);

  return 0;
}