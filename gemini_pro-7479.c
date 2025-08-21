//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: Ada Lovelace
#include <stdlib.h>
#include <stdio.h>

// A quick and easy routine, to compute the remainder after dividing
// by a number 255.
int mod255(int a)
{
  int r;
  asm volatile ("div %2" : "=a"(r) : "a"(a), "r"(255));
  return r;
}

// To compute the remainder  (a * b) % 255
int mymulmod255(int a, int b)
{
  int r;
  asm volatile ("imul %2" : "=a"(r) : "a"(a), "r"(b));
  return mod255(r);
}

// Print the QR codes that we have made
void print_qr_codes(int size, unsigned char *data)
{
  printf("This is how it looks like:\n\n");
  // iterate over entire array
  for (int i = 0; i < size; i++) {
    // iterare over every byte
    for (int j = 0; j < 8; j++) {
      printf("%s", (data[i] & (1 << j)) ? "■" : "□");
    }
    printf("\n");
  }
}

int main(void)
{
  // Size of QR code
  int size = 21;
  // "Hello World!" in UTF-8
  unsigned char *data = "Hello World!";

  //Create the matrix for QR code
  unsigned char qr[size][size];
  // Initialization of matrix
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      qr[i][j] = 0;
    }
  }

  // QR code generation
  // value in the center
  qr[size / 2][size / 2] = 1;
  // upper left
  qr[0][0] = 1;
  qr[1][0] = 1;
  qr[1][1] = 1;
  qr[0][2] = 1;
  // upper right
  qr[0][size - 1] = 1;
  qr[1][size - 2] = 1;
  qr[1][size - 3] = 1;
  qr[0][size - 4] = 1;
  // lower left
  qr[size - 1][0] = 1;
  qr[size - 2][1] = 1;
  qr[size - 3][1] = 1;
  qr[size - 4][0] = 1;
  // lower right
  qr[size - 1][size - 1] = 1;
  qr[size - 2][size - 2] = 1;
  qr[size - 3][size - 2] = 1;
  qr[size - 4][size - 1] = 1;

  // Fill the rest of the QR code matrix
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      int mul = mymulmod255(i, j);
      if (mul % 7 == 0) {
        qr[i][j] = 1;
      }
    }
  }

  // Print the QR code matrix
  print_qr_codes(size, (unsigned char *)qr);

  return 0;
}