//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {

   // Initialize the image with random values
   int image[HEIGHT][WIDTH];
   for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
         image[i][j] = rand() % 256;
      }
   }

   // Flip the image
   for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH/2; j++) {
         int temp = image[i][j];
         image[i][j] = image[i][WIDTH-1-j];
         image[i][WIDTH-1-j] = temp;
      }
   }

   // Change the brightness of the image
   for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
         image[i][j] += 50;
      }
   }

   // Change the contrast of the image
   for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
         image[i][j] = (image[i][j] - 128) * 2;
      }
   }

   // Print the modified image
   for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
         printf("%d ", image[i][j]);
      }
      printf("\n");
   }

   return 0;
}