//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the light states
#define LIGHT_OFF 0
#define LIGHT_ON 1

// Define the Romeo and Juliet characters
#define ROMEO 1
#define JULIET 2

// Define the light control functions
void turnLightOn(int light);
void turnLightOff(int light);

// Define the main function
int main() {
  // Initialize the light states
  int light1 = LIGHT_OFF;
  int light2 = LIGHT_OFF;

  // Romeo and Juliet enter the scene
  printf("Romeo: But soft! what light through yonder window breaks?\n");
  printf("Juliet: It is the east, and Juliet is the sun.\n");

  // Romeo turns on the light
  turnLightOn(light1);
  printf("Romeo: Arise, fair sun, and kill the envious moon,\n");
  printf("Who is already sick and pale with grief,\n");
  printf("That thou, her maid, art far more fair than she:\n");

  // Juliet turns on the other light
  turnLightOn(light2);
  printf("Juliet: O Romeo, Romeo! wherefore art thou Romeo?\n");
  printf("Deny thy father and refuse thy name;\n");
  printf("Or, if thou wilt not, be but sworn my love,\n");
  printf("And I'll no longer be a Capulet.\n");

  // Romeo and Juliet exit the scene
  printf("Romeo: I take thee at thy word:\n");
  printf("Call me but love, and I'll be new baptized;\n");
  printf("Henceforth I never will be Romeo.\n");

  // Turn off the lights
  turnLightOff(light1);
  turnLightOff(light2);

  return 0;
}

// Define the light control functions
void turnLightOn(int light) {
  if (light == LIGHT_OFF) {
    printf("The light is turned on.\n");
    light = LIGHT_ON;
  }
}

void turnLightOff(int light) {
  if (light == LIGHT_ON) {
    printf("The light is turned off.\n");
    light = LIGHT_OFF;
  }
}