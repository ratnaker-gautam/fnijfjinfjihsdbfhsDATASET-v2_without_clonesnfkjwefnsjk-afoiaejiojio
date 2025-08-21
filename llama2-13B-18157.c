//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
  int brave_level = 0;
  double math_magic = 0;

  // Brave math exercises

  brave_level = 1;
  math_magic = 2 + 2;
  if (math_magic != 4) {
    brave_level = 0;
  }

  brave_level = 2;
  math_magic = 4 / 2;
  if (math_magic != 2) {
    brave_level = 0;
  }

  brave_level = 3;
  math_magic = 2 * 2;
  if (math_magic != 4) {
    brave_level = 0;
  }

  // Magic math exercises

  brave_level = 1;
  math_magic = MAGIC_NUMBER * 2;
  if (math_magic != 84) {
    brave_level = 0;
  }

  brave_level = 2;
  math_magic = MAGIC_NUMBER / 2;
  if (math_magic != 21) {
    brave_level = 0;
  }

  brave_level = 3;
  math_magic = MAGIC_NUMBER + 2;
  if (math_magic != 44) {
    brave_level = 0;
  }

  // Final check

  if (brave_level == 3) {
    printf("You are a brave math warrior! Congratulations!\n");
  } else {
    printf("You are a cowardly math dwarf. Better luck next time.\n");
  }

  return 0;
}