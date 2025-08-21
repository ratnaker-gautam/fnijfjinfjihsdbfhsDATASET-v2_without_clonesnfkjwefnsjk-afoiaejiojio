//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: relaxed
#include <stdio.h>

// Define colors
#define COLOR_RED    "\033[31m"
#define COLOR_GREEN  "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE   "\033[34m"
#define COLOR_PURPLE "\033[35m"

// Define shapes
#define SHAPE_CIRCLE  "🔵"
#define SHAPE_SQUARE  "🔴"
#define SHAPE_TRIANGLE "🔹"

// Define patterns
#define PATTERN_STRIPE  "🔥"
#define PATTERN_POLKA  "🕺"
#define PATTERN_CHECKER "🔵🔴"

int main() {
  // Set up the canvas
  printf(COLOR_YELLOW "🎨 Canvas ready! 🎨\n");

  // Start drawing
  printf(COLOR_RED "🔴 Drawing a circle...\n");
  for (int i = 0; i < 10; i++) {
    printf(SHAPE_CIRCLE);
  }
  printf(COLOR_GREEN "🌱\n");

  // Draw a square
  printf(COLOR_BLUE "🔵 Drawing a square...\n");
  for (int i = 0; i < 10; i++) {
    printf(SHAPE_SQUARE);
  }
  printf(COLOR_PURPLE "🏰\n");

  // Draw a triangle
  printf(COLOR_RED "🔥 Drawing a triangle...\n");
  for (int i = 0; i < 10; i++) {
    printf(SHAPE_TRIANGLE);
  }
  printf(COLOR_YELLOW "🔴\n");

  // Add some patterns
  printf(PATTERN_STRIPE "🔥 Stripe pattern...\n");
  for (int i = 0; i < 10; i++) {
    printf(PATTERN_STRIPE);
  }
  printf(COLOR_GREEN "🌱\n");

  printf(PATTERN_POLKA "🕺 Polka dot pattern...\n");
  for (int i = 0; i < 10; i++) {
    printf(PATTERN_POLKA);
  }
  printf(COLOR_PURPLE "🏰\n");

  // Add some colorful text
  printf(COLOR_RED "💪 Rock on! 💪\n");
  printf(COLOR_GREEN "🌱 Green is cool! 🌱\n");
  printf(COLOR_BLUE "🔵 Blue is the wave! 🔵\n");
  printf(COLOR_PURPLE "🏰 Purple is the color of royalty! 🏰\n");

  return 0;
}