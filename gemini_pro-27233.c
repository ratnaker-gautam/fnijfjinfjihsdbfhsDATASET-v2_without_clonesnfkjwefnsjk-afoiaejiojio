//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the light states
typedef enum {
  LIGHT_OFF,
  LIGHT_ON,
  LIGHT_BLINKING
} light_state_t;

// Define the light commands
typedef enum {
  LIGHT_COMMAND_TURN_ON,
  LIGHT_COMMAND_TURN_OFF,
  LIGHT_COMMAND_BLINK
} light_command_t;

// Define the light struct
typedef struct {
  light_state_t state;
  int blink_interval;
} light_t;

// Initialize the light
light_t light = {
  .state = LIGHT_OFF,
  .blink_interval = 500
};

// Define the happy colors
const char *happy_colors[] = {
  "\033[31m", // Red
  "\033[32m", // Green
  "\033[33m", // Yellow
  "\033[34m", // Blue
  "\033[35m", // Magenta
  "\033[36m", // Cyan
  "\033[37m"  // White
};

// Print the light state in a happy color
void print_light_state() {
  switch (light.state) {
    case LIGHT_OFF:
      printf("\033[0mThe light is off.\n");
      break;
    case LIGHT_ON:
      printf("\033[32mThe light is on!\n");
      break;
    case LIGHT_BLINKING:
      printf("\033[33mThe light is blinking happily!\n");
      break;
  }
}

// Handle the light command
void handle_light_command(light_command_t command) {
  switch (command) {
    case LIGHT_COMMAND_TURN_ON:
      light.state = LIGHT_ON;
      print_light_state();
      break;
    case LIGHT_COMMAND_TURN_OFF:
      light.state = LIGHT_OFF;
      print_light_state();
      break;
    case LIGHT_COMMAND_BLINK:
      light.state = LIGHT_BLINKING;
      print_light_state();
      break;
  }
}

// Blink the light
void blink_light() {
  while (light.state == LIGHT_BLINKING) {
    // Turn the light on
    light.state = LIGHT_ON;
    print_light_state();
    
    // Sleep for half of the blink interval
    usleep(light.blink_interval / 2);
    
    // Turn the light off
    light.state = LIGHT_OFF;
    print_light_state();
    
    // Sleep for the other half of the blink interval
    usleep(light.blink_interval / 2);
  }
}

// Get a random happy color
char *get_random_happy_color() {
  return happy_colors[rand() % (sizeof(happy_colors) / sizeof(happy_colors[0]))];
}

// Print a happy message
void print_happy_message() {
  char *color = get_random_happy_color();
  printf("%sYay! The light is happy!\n", color);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));
  
  // Print a happy greeting
  char *color = get_random_happy_color();
  printf("%sHello! Let's play with the light!\n", color);
  
  // Loop forever
  while (1) {
    // Get a random light command
    light_command_t command = (light_command_t)(rand() % 3);
    
    // Handle the light command
    handle_light_command(command);
    
    // Blink the light if it is in the blinking state
    if (light.state == LIGHT_BLINKING) {
      blink_light();
    }
    
    // Print a happy message
    print_happy_message();
  }
  
  return 0;
}