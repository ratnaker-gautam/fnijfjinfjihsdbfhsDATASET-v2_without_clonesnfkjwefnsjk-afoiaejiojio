//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Let's create a world of characters, an infinite expanse of letters.
  char *universe = malloc(100000000);
  if (universe == NULL) {
    fprintf(stderr, "Failed to allocate memory for the universe. Aborting mission.\n");
    return 1;
  }
  memset(universe, 0, 100000000);

  // Now, let's scatter some celestial bodies, the stars of our string.
  int num_stars = 100000;
  for (int i = 0; i < num_stars; i++) {
    int star_position = rand() % 100000000;
    universe[star_position] = '*';
  }

  // Let's add some planets, orbiting the stars in their gravitational pull.
  int num_planets = 1000000;
  for (int i = 0; i < num_planets; i++) {
    int planet_position = rand() % 100000000;
    if (universe[planet_position] == '*') {
      universe[planet_position] = 'o';
    }
  }

  // Now, let's create life on some of these planets, the inhabitants of our string.
  int num_life_forms = 1000000;
  for (int i = 0; i < num_life_forms; i++) {
    int life_form_position = rand() % 100000000;
    if (universe[life_form_position] == 'o') {
      universe[life_form_position] = 'H';
    }
  }

  // Let's print out this cosmic tapestry, our string filled with celestial wonders.
  printf("Behold, the universe:\n%s\n", universe);

  // Now, let's send a spaceship, a cursor, to explore this vast expanse.
  int cursor_position = 0;
  while (1) {
    // Let the user control the spaceship with commands.
    char command;
    printf("Enter a command (w for up, s for down, a for left, d for right, q to quit): ");
    scanf(" %c", &command);

    // Move the cursor accordingly.
    switch (command) {
      case 'w':
        if (cursor_position >= 100000000) {
          printf("Cannot move up, already at the top of the universe.\n");
        } else {
          cursor_position -= 100000000;
        }
        break;
      case 's':
        if (cursor_position + 100000000 >= 100000000) {
          printf("Cannot move down, already at the bottom of the universe.\n");
        } else {
          cursor_position += 100000000;
        }
        break;
      case 'a':
        if (cursor_position % 100000000 == 0) {
          printf("Cannot move left, already at the leftmost edge of the universe.\n");
        } else {
          cursor_position--;
        }
        break;
      case 'd':
        if (cursor_position % 100000000 == 99999999) {
          printf("Cannot move right, already at the rightmost edge of the universe.\n");
        } else {
          cursor_position++;
        }
        break;
      case 'q':
        printf("Exiting the universe. Farewell, intrepid explorer.\n");
        free(universe);
        return 0;
    }

    // Display the cursor's current position.
    printf("Cursor position: %d\n", cursor_position);
  }

  return 0;
}