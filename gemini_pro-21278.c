//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: ephemeral
// A kaleidoscopic canvas to paint with pixels,
// Where each dance paints a story, pixel by pixel.

#include <stdio.h>
#include <stdlib.h>

struct Image {
  int width;
  int height;
  unsigned char *pixels;
};

// A whirlwind to flip the image, turning it upside down.
void flip_vertical(struct Image *image) {
  for (int i = 0; i < image->height / 2; i++) {
    for (int j = 0; j < image->width; j++) {
      unsigned char temp = image->pixels[i * image->width + j];
      image->pixels[i * image->width + j] = image->pixels[(image->height - i - 1) * image->width + j];
      image->pixels[(image->height - i - 1) * image->width + j] = temp;
    }
  }
}

// A sunbeam to brighten the image, casting a warm glow.
// A gloomy night to darken it, painting shades of melancholy.
void adjust_brightness(struct Image *image, int brightness) {
  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      int new_value = (int)image->pixels[i * image->width + j] + brightness;
      if (new_value < 0) new_value = 0;
      if (new_value > 255) new_value = 255;
      image->pixels[i * image->width + j] = (unsigned char)new_value;
    }
  }
}

// A contrast knob to turn up the drama, enhancing the differences,
// Or turn it down to soften the image, bathing it in a gentle haze.
void adjust_contrast(struct Image *image, int contrast) {
  double factor = (259.0 * (contrast + 255.0)) / (255.0 * (259.0 - contrast));
  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      int new_value = factor * (image->pixels[i * image->width + j] - 128.0) + 128.0;
      if (new_value < 0) new_value = 0;
      if (new_value > 255) new_value = 255;
      image->pixels[i * image->width + j] = (unsigned char)new_value;
    }
  }
}

// A kaleidoscopic brush to paint the image, pixel by pixel.
void paint_image(struct Image *image, unsigned char *pixels) {
  for (int i = 0; i < image->height; i++) {
    for (int j = 0; j < image->width; j++) {
      image->pixels[i * image->width + j] = pixels[i * image->width + j];
    }
  }
}

int main() {
  // An empty canvas, waiting to be filled with colors and light.
  struct Image image;
  image.width = 1024;
  image.height = 768;
  image.pixels = malloc(image.width * image.height * sizeof(unsigned char));

  // A rainbow of pixels to paint the canvas.
  unsigned char pixels[1024 * 768];
  for (int i = 0; i < 1024 * 768; i++) {
    pixels[i] = rand() % 256;
  }

  paint_image(&image, pixels);
  flip_vertical(&image);
  adjust_brightness(&image, 50);
  adjust_contrast(&image, 20);

  // A window to display the masterpiece.
  // ... (code for displaying the image)

  // When the masterpiece is no longer needed, it fades away.
  free(image.pixels);
  return 0;
}