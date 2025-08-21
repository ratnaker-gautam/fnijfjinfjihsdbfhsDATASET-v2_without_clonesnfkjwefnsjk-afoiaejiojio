//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to generate a surprised message
void surprised(void) {
  int i, j, k, l;
  char message[100];

  // Generate a random number between 1 and 10
  srand(time(NULL));
  int num = rand() % 10 + 1;

  // Create a surprised message based on the number
  switch (num) {
    case 1:
      strcpy(message, "Oh my gosh! 😱");
      break;
    case 2:
      strcpy(message, "Wow, that's surprising! 😲");
      break;
    case 3:
      strcpy(message, "Holy cow! 😳");
      break;
    case 4:
      strcpy(message, "Whoa, that's wild! 😵");
      break;
    case 5:
      strcpy(message, "Gasp! 😱");
      break;
    case 6:
      strcpy(message, "Blimey! 😲");
      break;
    case 7:
      strcpy(message, "Well, well, well! 😳");
      break;
    case 8:
      strcpy(message, "Good grief! 😵");
      break;
    case 9:
      strcpy(message, "Good heavens! 😱");
      break;
    case 10:
      strcpy(message, "Oh my stars! 😲");
      break;
    default:
      strcpy(message, "That's unexpected! 😳");
      break;
  }

  // Print the surprised message
  printf("Surprise! 😱 %s\n", message);
}

int main() {
  surprised();
  return 0;
}