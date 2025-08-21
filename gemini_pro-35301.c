//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

static unsigned tlStates = 0x00; // R Y G

#define SET_R_RED()     tlStates &= ~0x01
#define SET_R_YELLOW()  tlStates &= ~0x02
#define SET_R_GREEN()   tlStates |=  0x01

#define SET_Y_RED()     tlStates &= ~0x04
#define SET_Y_YELLOW()  tlStates |=  0x02
#define SET_Y_GREEN()   tlStates &= ~0x06

#define SET_G_RED()     tlStates &= ~0x01
#define SET_G_YELLOW()  tlStates |=  0x04
#define SET_G_GREEN()   tlStates |=  0x06

#define R_IS_RED()     !(tlStates & 0x01)
#define R_IS_YELLOW()  !(tlStates & 0x02)
#define R_IS_GREEN()   (tlStates & 0x01)

#define Y_IS_RED()     !(tlStates & 0x04)
#define Y_IS_YELLOW()  (tlStates & 0x02)
#define Y_IS_GREEN()   !(tlStates & 0x06)

#define G_IS_RED()     !(tlStates & 0x01)
#define G_IS_YELLOW()  (tlStates & 0x04)
#define G_IS_GREEN()   (tlStates & 0x06)

#define TIMER(msecs)    usleep(1000 * msecs)

int main() {
  while (1) {
    if (R_IS_GREEN()) {
      printf("R: [G] Y R\n");
      SET_R_YELLOW();
      TIMER(3);
    }
    if (R_IS_YELLOW()) {
      printf("R: R [Y] R\n");
      SET_R_RED();
      TIMER(1);
    }
    if (R_IS_RED()) {
      printf("R: R Y [R]\n");
      SET_Y_GREEN();
      TIMER(6);
    }
    if (Y_IS_GREEN()) {
      printf("Y: R [G] Y\n");
      SET_Y_YELLOW();
      TIMER(3);
    }
    if (Y_IS_YELLOW()) {
      printf("Y: R R [Y]\n");
      SET_Y_RED();
      TIMER(1);
    }
    if (Y_IS_RED()) {
      printf("Y: R Y [R]\n");
      SET_G_GREEN();
      TIMER(6);
    }
    if (G_IS_GREEN()) {
      printf("G: R Y [G]\n");
      SET_G_YELLOW();
      TIMER(3);
    }
    if (G_IS_YELLOW()) {
      printf("G: R [Y] R\n");
      SET_G_RED();
      TIMER(1);
    }
  }
  return EXIT_SUCCESS;
}