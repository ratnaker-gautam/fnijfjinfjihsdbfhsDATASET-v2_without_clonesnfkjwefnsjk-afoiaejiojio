//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: Romeo and Juliet
// Romeo and Juliet, the Recursive Tale

#include <stdio.h>

// Romeo and Juliet's Houses
enum House {
  MONTAGUE,
  CAPULET,
  NEUTRAL
};

// Characters
struct Character {
  char *name;
  enum House house;
};

// The Play
struct Play {
  // Characters
  struct Character romeo;
  struct Character juliet;

  // Scene Counter
  int scene_count;
};

// Initializes the play with the given names and houses.
void init_play(struct Play *play, char *romeo_name, enum House romeo_house, char *juliet_name, enum House juliet_house) {
  play->romeo.name = romeo_name;
  play->romeo.house = romeo_house;

  play->juliet.name = juliet_name;
  play->juliet.house = juliet_house;

  play->scene_count = 0;
}

// Recursively plays out the next scene of Romeo and Juliet.
void play_scene(struct Play *play) {
  play->scene_count++;

  // Scene: Romeo meets Juliet
  if (play->scene_count == 1) {
    printf("Scene %d - The Ball\n", play->scene_count);
    printf("%s (from House Montague) meets %s (from House Capulet)\n", play->romeo.name, play->juliet.name);

  // Scene: Romeo and Juliet fall in love
  } else if (play->scene_count == 2) {
    printf("Scene %d - The Balcony\n", play->scene_count);
    printf("%s and %s fall deeply in love\n", play->romeo.name, play->juliet.name);

  // Scene: Romeo and Juliet marry in secret
  } else if (play->scene_count == 3) {
    printf("Scene %d - The Wedding\n", play->scene_count);
    printf("%s and %s secretly exchange vows\n", play->romeo.name, play->juliet.name);

  // Scene: Romeo kills Tybalt
  } else if (play->scene_count == 4) {
    printf("Scene %d - The Duel\n", play->scene_count);
    printf("%s kills %s (from House Capulet)\n", play->romeo.name, "Tybalt");

  // Scene: Romeo is banished
  } else if (play->scene_count == 5) {
    printf("Scene %d - The Banishment\n", play->scene_count);
    printf("%s is banished from Verona\n", play->romeo.name);

  // Scene: Juliet takes a potion
  } else if (play->scene_count == 6) {
    printf("Scene %d - The Potion\n", play->scene_count);
    printf("%s drinks a potion to appear dead\n", play->juliet.name);

  // Scene: Romeo returns and finds Juliet apparently dead
  } else if (play->scene_count == 7) {
    printf("Scene %d - The Tomb\n", play->scene_count);
    printf("%s returns and finds %s apparently dead\n", play->romeo.name, play->juliet.name);

  // Scene: Romeo kills himself
  } else if (play->scene_count == 8) {
    printf("Scene %d - The Dagger\n", play->scene_count);
    printf("%s kills himself with a dagger\n", play->romeo.name);

  // Scene: Juliet awakens to find Romeo dead
  } else if (play->scene_count == 9) {
    printf("Scene %d - The Awakening\n", play->scene_count);
    printf("%s awakens to find %s dead\n", play->juliet.name, play->romeo.name);

  // Scene: Juliet kills herself
  } else if (play->scene_count == 10) {
    printf("Scene %d - The Poison\n", play->scene_count);
    printf("%s kills herself with a poison\n", play->juliet.name);

  // Epilogue
  } else {
    printf("Epilogue - The Aftermath\n");
    printf("The Montagues and Capulets reconcile, vowing to end their feud\n");
  }
}

// Main function
int main() {
  // Create the play
  struct Play play;

  // Initialize the characters
  init_play(&play, "Romeo", MONTAGUE, "Juliet", CAPULET);

  // Play out the scenes
  while (play.scene_count < 11) {
    play_scene(&play);
  }

  return 0;
}