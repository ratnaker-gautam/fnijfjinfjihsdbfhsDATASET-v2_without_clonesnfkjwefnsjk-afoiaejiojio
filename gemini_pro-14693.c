//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: happy
// C Smart Home Light Control Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define light states
#define OFF 0
#define ON 1
#define DIM 2

// Define light colors
#define WHITE 0
#define RED 1
#define GREEN 2
#define BLUE 3

// Create a structure to represent a light
typedef struct
{
  int state;
  int color;
  int brightness;
} light;

// Create an array of lights
light lights[4];

// Initialize the lights
void init_lights()
{
  for (int i = 0; i < 4; i++)
  {
    lights[i].state = OFF;
    lights[i].color = WHITE;
    lights[i].brightness = 100;
  }
}

// Turn a light on
void turn_on(int light_number)
{
  lights[light_number].state = ON;
}

// Turn a light off
void turn_off(int light_number)
{
  lights[light_number].state = OFF;
}

// Dim a light
void dim(int light_number, int brightness)
{
  if (brightness >= 0 && brightness <= 100)
  {
    lights[light_number].state = DIM;
    lights[light_number].brightness = brightness;
  }
}

// Change the color of a light
void set_color(int light_number, int color)
{
  lights[light_number].color = color;
}

// Print the status of all lights
void print_lights()
{
  printf("Light Status:\n");
  for (int i = 0; i < 4; i++)
  {
    printf("Light %d: ", i + 1);
    if (lights[i].state == OFF)
    {
      printf("Off\n");
    }
    else if (lights[i].state == ON)
    {
      printf("On, ");
    }
    else if (lights[i].state == DIM)
    {
      printf("Dimmed, ");
    }

    switch (lights[i].color)
    {
    case WHITE:
      printf("White\n");
      break;
    case RED:
      printf("Red\n");
      break;
    case GREEN:
      printf("Green\n");
      break;
    case BLUE:
      printf("Blue\n");
      break;
    }

    printf("Brightness: %d%%\n", lights[i].brightness);
  }
}

// Main function
int main()
{
  // Initialize the lights
  init_lights();

  // Turn on light 1
  turn_on(0);

  // Dim light 2 to 50% brightness
  dim(1, 50);

  // Change the color of light 3 to green
  set_color(2, GREEN);

  // Turn off light 4
  turn_off(3);

  // Print the status of all lights
  print_lights();

  return 0;
}