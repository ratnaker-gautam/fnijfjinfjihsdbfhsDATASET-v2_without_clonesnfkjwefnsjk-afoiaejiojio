//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 51
#define HEIGHT 15
#define MAX_PIXEL 255
#define MIN_PIXEL 0
#define ASCII_SIZE 94

// Array of ASCII characters
const char ascii_art[ASCII_SIZE] = {
  '`', '~', '!', '@', '#', '%', '^', '&', '*', '(', ')', '_', '+', '=', '{', '|', '}', '[]', ';', ':', '"', '\'', '<', '>', ',', '.', '?'
};

// Function to convert grayscale pixel intensity to ASCII character
char pixel_to_ascii(int intensity) {
  int index = (int)floor((int)log((double)(intensity + 1)) / log(1.25) + 1) % ASCII_SIZE;
  return ascii_art[index];
}

// Function to print ASCII art
void print_ascii_art(char art[][WIDTH], int width, int height) {
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      printf("%c", art[y][x]);
    }
    printf("\n");
  }
}

// Function to load image
void load_image(unsigned char image[][WIDTH], int width, int height, const char file_path[]) {
  FILE *file = fopen(file_path, "rb");
  fread(image, sizeof(unsigned char), width * height, file);
  fclose(file);
}

// Main function
int main() {
  srand(time(NULL));

  unsigned char image[HEIGHT][WIDTH];
  load_image(image, WIDTH, HEIGHT, "image.pgm");

  char ascii_image[HEIGHT][WIDTH];

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      ascii_image[y][x] = pixel_to_ascii(image[y][x]);
    }
  }

  print_ascii_art(ascii_image, WIDTH, HEIGHT);

  printf("\nDid you find the hidden message? Type 'yes' if you did, or 'no' if you didn't.\n");

  char answer[10];
  scanf("%s", answer);

  if (strcmp(answer, "yes") == 0) {
    printf("\nCongratulations! You've unlocked the secret ASCII art message.\n");
  } else {
    printf("\nBetter luck next time! The message reads: 'Keep Calm and Code On'.\n");
  }

  return 0;
}