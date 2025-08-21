//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int width;
  int height;
  char **data;
} Image;

Image *create_image(int width, int height) {
  Image *image = malloc(sizeof(Image));
  if (image == NULL) {
    return NULL;
  }

  image->width = width;
  image->height = height;
  image->data = malloc(sizeof(char *) * height);
  if (image->data == NULL) {
    free(image);
    return NULL;
  }

  for (int i = 0; i < height; i++) {
    image->data[i] = malloc(sizeof(char) * width);
    if (image->data[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(image->data[j]);
      }
      free(image->data);
      free(image);
      return NULL;
    }
  }

  return image;
}

void destroy_image(Image *image) {
  for (int i = 0; i < image->height; i++) {
    free(image->data[i]);
  }
  free(image->data);
  free(image);
}

void set_pixel(Image *image, int x, int y, char c) {
  if (x >= 0 && x < image->width && y >= 0 && y < image->height) {
    image->data[y][x] = c;
  }
}

void draw_line(Image *image, int x1, int y1, int x2, int y2, char c) {
  int dx = abs(x2 - x1);
  int dy = abs(y2 - y1);

  int sx = x1 < x2 ? 1 : -1;
  int sy = y1 < y2 ? 1 : -1;

  int err = dx - dy;

  while (x1 != x2 || y1 != y2) {
    set_pixel(image, x1, y1, c);

    int e2 = 2 * err;
    if (e2 > -dy) {
      err -= dy;
      x1 += sx;
    }
    if (e2 < dx) {
      err += dx;
      y1 += sy;
    }
  }
}

void draw_heart(Image *image, int x, int y, int size, char c) {
  int x0 = x + size / 2;
  int y0 = y + size / 2;

  for (int i = -size / 2; i <= size / 2; i++) {
    for (int j = -size / 2; j <= size / 2; j++) {
      int dx = abs(i - x0);
      int dy = abs(j - y0);

      if (dx * dx + dy * dy <= size * size / 4) {
        set_pixel(image, x + i, y + j, c);
      }
    }
  }
}

void draw_text(Image *image, int x, int y, char *text, char c) {
  int len = strlen(text);

  for (int i = 0; i < len; i++) {
    char c = text[i];

    int width = 8;
    int height = 8;

    char *data = " .,:;i+*#%@";

    for (int j = 0; j < height; j++) {
      for (int k = 0; k < width; k++) {
        int b = (c >> (7 - k)) & 1;
        set_pixel(image, x + i * width + k, y + j, data[b * height + j]);
      }
    }
  }
}

void print_image(Image *image) {
  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      printf("%c", image->data[i][j]);
    }
    printf("\n");
  }
}

int main() {
  Image *image = create_image(100, 100);
  if (image == NULL) {
    return 1;
  }

  draw_heart(image, 50, 50, 20, '.');
  draw_text(image, 30, 80, "I love you", '*');

  print_image(image);

  destroy_image(image);

  return 0;
}