//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH  800
#define HEIGHT 600

int main(int argc, char** argv) {
  uint8_t* img = malloc(WIDTH * HEIGHT * 3);
  memset(img, 0, WIDTH * HEIGHT * 3);

  int ox = 0, oy = 0, ox2 = 0, oy2 = 0;
  int g = 0, b = 0, r = 0;

  while(1) {
    char buf[1024];
    int n = scanf("%s", buf);
    if(n <= 0) break;

    if(!strcmp(buf, "c")) { r = g = b = g; }
    if(!strcmp(buf, "r")) memset(img, r, WIDTH * HEIGHT * 3);
    if(!strcmp(buf, "g")) memset(img, g, WIDTH * HEIGHT * 3);
    if(!strcmp(buf, "b")) memset(img, b, WIDTH * HEIGHT * 3);
    if(!strcmp(buf, "f")) { int c = fgetc(stdin); fgetc(stdin); memset(img + oy * WIDTH * 3 + 3 * ox, c, WIDTH * HEIGHT * 3 - 3 * ox - oy * WIDTH * 3); }
    if(!strcmp(buf, "l")) {
      int x1, y1; scanf(" %d %d", &x1, &y1);
      int c1 = img[(y1) * WIDTH * 3 + 3 * (x1)];
      int c2 = img[(y1) * WIDTH * 3 + 3 * (x1) + 1];
      int c3 = img[(y1) * WIDTH * 3 + 3 * (x1) + 2];
      int c4 = img[(y1) * WIDTH * 3 + 3 * (x1 - 1)];
      int c5 = img[(y1) * WIDTH * 3 + 3 * (x1 - 1) + 1];
      int c6 = img[(y1) * WIDTH * 3 + 3 * (x1 - 1) + 2];
      int c7 = img[(y1) * WIDTH * 3 + 3 * (x1 + 1)];
      int c8 = img[(y1) * WIDTH * 3 + 3 * (x1 + 1) + 1];
      int c9 = img[(y1) * WIDTH * 3 + 3 * (x1 + 1) + 2];
      int c10 = img[(y1 - 1) * WIDTH * 3 + 3 * (x1)];
      int c11 = img[(y1 - 1) * WIDTH * 3 + 3 * (x1) + 1];
      int c12 = img[(y1 - 1) * WIDTH * 3 + 3 * (x1) + 2];
      int c13 = img[(y1 + 1) * WIDTH * 3 + 3 * (x1)];
      int c14 = img[(y1 + 1) * WIDTH * 3 + 3 * (x1) + 1];
      int c15 = img[(y1 + 1) * WIDTH * 3 + 3 * (x1) + 2];
      r = (c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8 + c9 + c10 + c11 + c12 + c13 + c14 + c15) / 15;
      g = (c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8 + c9 + c10 + c11 + c12 + c13 + c14 + c15) / 15;
      b = (c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8 + c9 + c10 + c11 + c12 + c13 + c14 + c15) / 15;
      img[(y1) * WIDTH * 3 + 3 * (x1)] = r;
      img[(y1) * WIDTH * 3 + 3 * (x1) + 1] = g;
      img[(y1) * WIDTH * 3 + 3 * (x1) + 2] = b;
    }
    if(!strcmp(buf, "r")) {
      int x1, y1, x2, y2; scanf(" %d %d %d %d", &x1, &y1, &x2, &y2);
      for(int j = y1; j <= y2; ++j) {
        for(int k = x1; k <= x2; ++k) {
          img[j * WIDTH * 3 + 3 * k] = r;
          img[j * WIDTH * 3 + 3 * k + 1] = g;
          img[j * WIDTH * 3 + 3 * k + 2] = b;
        }
      }
    }
    if(!strcmp(buf, "q")) break;
    if(!strcmp(buf, "m")) { scanf(" %d %d", &ox, &oy); }
    if(!strcmp(buf, "d")) { scanf(" %d %d %d %d", &ox, &oy, &ox2, &oy2); }
  }

  fwrite(img, 1, WIDTH * HEIGHT * 3, stdout);

  return 0;
}