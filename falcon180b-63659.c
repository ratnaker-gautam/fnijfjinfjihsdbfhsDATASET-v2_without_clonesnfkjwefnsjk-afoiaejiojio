//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: medieval
#include <stdio.h>

int main() {
  /* Declare variables */
  int castle_door_status = 0b01101100; /* 110 = open, 001 = closed */
  int knight_status = 0b00010001; /* 001 = alive, 000 = dead */
  int dragon_status = 0b11111111; /* 111 = alive, 000 = dead */
  int treasure_chest_status = 0b10101010; /* 101 = locked, 010 = unlocked */
  
  /* Bitwise operations */
  /* Check if the castle door is open */
  if (castle_door_status & 0b00000100) {
    printf("The castle door is open.\n");
  } else {
    printf("The castle door is closed.\n");
  }
  
  /* Check if the knight is alive */
  if (knight_status & 0b00000001) {
    printf("The knight is alive.\n");
  } else {
    printf("The knight is dead.\n");
  }
  
  /* Check if the dragon is alive */
  if (dragon_status & 0b00000001) {
    printf("The dragon is alive.\n");
  } else {
    printf("The dragon is dead.\n");
  }
  
  /* Check if the treasure chest is locked */
  if (treasure_chest_status & 0b00000100) {
    printf("The treasure chest is locked.\n");
  } else {
    printf("The treasure chest is unlocked.\n");
  }
  
  /* Shift operations */
  /* Shift the castle door status left by 2 bits */
  castle_door_status <<= 2;
  printf("The new castle door status is: %d\n", castle_door_status);
  
  /* Shift the knight status right by 3 bits */
  knight_status >>= 3;
  printf("The new knight status is: %d\n", knight_status);
  
  /* Complement operations */
  /* Complement the dragon status */
  dragon_status = ~dragon_status;
  printf("The complemented dragon status is: %d\n", dragon_status);
  
  /* AND operations */
  /* Check if the knight is alive and the dragon is dead */
  if ((knight_status & 0b00000001) &&!(dragon_status & 0b00000001)) {
    printf("The knight has defeated the dragon.\n");
  } else {
    printf("The dragon is still alive.\n");
  }
  
  /* OR operations */
  /* Check if the castle door is open or the treasure chest is unlocked */
  if ((castle_door_status & 0b00000100) || (treasure_chest_status & 0b00000100)) {
    printf("There is a way out of the castle.\n");
  } else {
    printf("There is no way out of the castle.\n");
  }
  
  /* XOR operations */
  /* XOR the castle door status and the treasure chest status */
  int result = castle_door_status ^ treasure_chest_status;
  printf("The XOR result of the castle door status and the treasure chest status is: %d\n", result);
  
  /* Return 0 to indicate successful execution */
  return 0;
}