//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: post-apocalyptic
// In the desolate ruins of a once-vibrant civilization, amidst the shattered remains of technology, a lone survivor named Scav scavenges for remnants of the old world.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declarations for our primitive light controller
char* rusty_wires[100]; // Array to simulate an array of rusty wires
int dimmers[100]; // Array to simulate an array of toggle switches
char power_source[100]; // String to represent the power source

// Main function: the core of our post-apocalyptic light controller
int main() {
  printf("\n** Scav's Light Control System **\n\n");

  // Power up the system using salvaged batteries
  strcpy(power_source, "Salvaged Batteries");
  printf("Power Source: %s\n", power_source);

  // Scavenge for rusty wires and toggle switches
  int num_wires, num_dimmers;
  printf("Enter number of wires: ");
  scanf("%d", &num_wires);
  printf("Enter number of dimmers: ");
  scanf("%d", &num_dimmers);

  for (int i = 0; i < num_wires; i++) {
    rusty_wires[i] = malloc(100);
    printf("Enter wire %d: ", i + 1);
    scanf("%s", rusty_wires[i]);
  }

  for (int i = 0; i < num_dimmers; i++) {
    printf("Enter dimmer %d (0 for off, 100 for full brightness): ", i + 1);
    scanf("%d", &dimmers[i]);
  }

  // Control the lights using scavenged dimmers
  char command[100];
  while (strcmp(command, "exit") != 0) {
    printf("\nEnter command (connect, disconnect, dim, brighten, exit): ");
    scanf("%s", command);

    if (strcmp(command, "connect") == 0) {
      int wire_index;
      printf("Enter wire index to connect: ");
      scanf("%d", &wire_index);
      printf("Wire %s connected.\n", rusty_wires[wire_index - 1]);
    } else if (strcmp(command, "disconnect") == 0) {
      int wire_index;
      printf("Enter wire index to disconnect: ");
      scanf("%d", &wire_index);
      printf("Wire %s disconnected.\n", rusty_wires[wire_index - 1]);
    } else if (strcmp(command, "dim") == 0) {
      int dimmer_index, intensity;
      printf("Enter dimmer index to dim: ");
      scanf("%d", &dimmer_index);
      printf("Enter intensity (0-100): ");
      scanf("%d", &intensity);
      dimmers[dimmer_index - 1] -= intensity;
      printf("Dimmer %d intensity reduced to %d.\n", dimmer_index, dimmers[dimmer_index - 1]);
    } else if (strcmp(command, "brighten") == 0) {
      int dimmer_index, intensity;
      printf("Enter dimmer index to brighten: ");
      scanf("%d", &dimmer_index);
      printf("Enter intensity (0-100): ");
      scanf("%d", &intensity);
      dimmers[dimmer_index - 1] += intensity;
      printf("Dimmer %d intensity increased to %d.\n", dimmer_index, dimmers[dimmer_index - 1]);
    }
  }

  // Cleanup before Scav ventures back into the wasteland
  for (int i = 0; i < num_wires; i++) {
    free(rusty_wires[i]);
  }

  printf("Exiting Scav's Light Control System.\n");
  return 0;
}