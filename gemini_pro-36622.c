//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Juliet and Romeo's houses
#define JULIET_HOUSE (1 << 0)
#define ROMEO_HOUSE (1 << 1)

// Direction flags
#define NORTH (1 << 2)
#define EAST (1 << 3)
#define SOUTH (1 << 4)
#define WEST (1 << 5)

// Characters
#define JULIET (1 << 6)
#define ROMEO (1 << 7)

// Walls and gate between houses
#define WALL_JULIET_N (1 << 8)
#define WALL_ROMEO_E (1 << 9)
#define GATE_JULIET_S (1 << 10)
#define GATE_ROMEO_W (1 << 11)

// Balcony and window
#define BALCONY_JULIET (1 << 12)
#define WINDOW_ROMEO (1 << 13)

// Positions of Romeo and Juliet
int romeo_position = ROMEO_HOUSE | EAST;
int juliet_position = JULIET_HOUSE | BALCONY_JULIET;

// Main function
int main() {

  // Display the initial positions
  printf("Romeo is at %s, facing %s.\n", romeo_position & ROMEO_HOUSE ? "Romeo's house" : "Juliet's house", romeo_position & EAST ? "East" : "West");
  printf("Juliet is at %s, facing %s.\n", juliet_position & JULIET_HOUSE ? "Juliet's house" : "Romeo's house", juliet_position & BALCONY_JULIET ? "Balcony" : "Window");

  // Romeo moves East to the gate
  romeo_position |= GATE_ROMEO_W;
  printf("Romeo moves East to the gate.\n");

  // Juliet opens the gate
  juliet_position ^= GATE_JULIET_S;
  printf("Juliet opens the gate.\n");

  // Romeo enters Juliet's house
  romeo_position = JULIET_HOUSE | GATE_JULIET_S;
  printf("Romeo enters Juliet's house.\n");

  // Romeo and Juliet meet
  romeo_position |= JULIET;
  juliet_position |= ROMEO;
  printf("Romeo and Juliet meet!\n");

  // Romeo and Juliet move to the balcony
  romeo_position |= BALCONY_JULIET;
  juliet_position |= BALCONY_JULIET;
  printf("Romeo and Juliet move to the balcony.\n");

  // Romeo and Juliet kiss
  romeo_position |= JULIET | ROMEO;
  juliet_position |= JULIET | ROMEO;
  printf("Romeo and Juliet kiss! Love conquers all!\n");

  return 0;
}