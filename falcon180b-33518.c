//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
   // Initialize image data
   int image[WIDTH][HEIGHT];
   for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
         image[i][j] = rand() % 256;
      }
   }

   // Flip image horizontally
   for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
         int temp = image[i][j];
         image[i][j] = image[WIDTH - i - 1][j];
         image[WIDTH - i - 1][j] = temp;
      }
   }

   // Change brightness and contrast
   int brightness = 50;
   int contrast = 20;
   for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
         image[i][j] += brightness;
         if (image[i][j] > 255) {
            image[i][j] = 255;
         } else if (image[i][j] < 0) {
            image[i][j] = 0;
         }
         image[i][j] = (image[i][j] * contrast) / 100 + (255 - image[i][j]) * (100 - contrast) / 100;
      }
   }

   // Display image
   for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
         printf("%d ", image[i][j]);
      }
      printf("\n");
   }

   return 0;
}