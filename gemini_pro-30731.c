//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: happy
#include <stdio.h>

int main() {
  // Let's dance and sing with the stars!

  int width = 20;  // The night sky's canvas width

  // Twinkling stars all around, let's count them down
  for (int starCount = 0; starCount < 1000; starCount++) {

    // Each star's position in the sky
    int starX = rand() % width;
    int starY = rand() % width;

    // Light up the star with a glimmering hue
    printf("* ");

    // Now let's add some movement to the starry blue
    if (starCount % 10 == 0) {
      printf("\n");  // A new line for every 10th star
    }
  }

  printf("\n\n");  // A clear night sky for a peaceful sight

  // Now let's create a constellation, oh so grand
  // A shining heart that fills the land

  int heartSize = 10;  // Our heart's size, a symbol of love's might

  // Draw the left side, beating with grace
  for (int y = 0; y < heartSize; y++) {
    for (int x = 0; x < heartSize; x++) {
      // A crescent shape, embracing the night
      if (x < heartSize / 2 && y > x) {
        printf(" *");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }

  // Complete the heart, with its right side's art
  for (int y = 0; y < heartSize; y++) {
    for (int x = heartSize / 2; x < heartSize; x++) {
      // Mirroring the left, a perfect fit
      if (x > heartSize / 2 && y < heartSize - 1 - x) {
        printf("* ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }

  printf("\n\n");  // A starry sky, with love's gentle glow

  return 0;
}