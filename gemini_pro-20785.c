//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define STATE_MACHINE_COUNT 6

typedef enum {
   WALK,
   FLASH_RED,
   STOP,
   FLASH_YELLOW,
   GO,
   FLASH_GREEN
} TrafficLightState;

static TrafficLightState state_machine[] = {
   [0] = WALK,
   [1] = FLASH_RED,
   [2] = STOP,
   [3] = FLASH_YELLOW,
   [4] = GO,
   [5] = FLASH_GREEN
};

static uint8_t state_machine_index = 0;

void flash(uint8_t color) {
   printf("Flashing %s\n", (color == RED) ? "Red" : "Yellow");
   sleep(1);
   printf("Flashing %s\n", (color == RED) ? "Red" : "Yellow");
   sleep(1);
}

void run_state_machine() {
   TrafficLightState state = state_machine[state_machine_index];
   switch (state) {
      case WALK:
         printf("Walk\n");
         sleep(5);
         state_machine_index++;
         break;
      case FLASH_RED:
         flash(RED);
         state_machine_index++;
         break;
      case STOP:
         printf("Stop\n");
         sleep(5);
         state_machine_index++;
         break;
      case FLASH_YELLOW:
         flash(YELLOW);
         state_machine_index++;
         break;
      case GO:
         printf("Go\n");
         sleep(5);
         state_machine_index++;
         break;
      case FLASH_GREEN:
         flash(GREEN);
         state_machine_index = 0;
         break;
   }
}

int main() {
   while (true) {
      run_state_machine();
   }
   return 0;
}