//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: romantic
// A lyrical symphony of lights and melodies for an enchanting evening

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maestro of our smart home
const char *LIGHTS = "lights";
const char *MUSIC = "music";

// Sketch the blueprints of our smart abode
typedef struct {
  int intensity;
  int color;
} Light;

typedef struct {
  char *track;
  int volume;
} Music;

// Create the canvas of our smart home
Light lights[4] = {
  {100, 0xFF0000},
  {100, 0x00FF00},
  {100, 0x0000FF},
  {100, 0xFFFFFF}
};

Music music = {
  "Moonlight Sonata",
  50
};

// Set the stage for our romantic evening
void setAmbiance(const char *device, int value) {
  if (!strcmp(device, LIGHTS)) {
    for (int i = 0; i < 4; i++) {
      lights[i].intensity = value;
    }
    printf("Lights dimmed to a tender glow of %d%%\n", value);
  } else if (!strcmp(device, MUSIC)) {
    music.volume = value;
    printf("Music set to a gentle volume of %d%%\n", value);
  }
}

// Play the grand finale
void playSerenade() {
  printf("**Serenade begins**\n");
  printf("Lights dance gracefully, painting the room with hues of passion\n");
  printf("Music soars, filling the air with a symphony of love\n");
  printf("Immerse yourself in this enchanting embrace, my beloved\n");
  printf("May this evening be a testament to our everlasting bond\n");
  printf("**Serenade ends**\n");
}

// Conduct the symphony
int main() {
  // Set the mood
  setAmbiance(LIGHTS, 50);
  setAmbiance(MUSIC, 30);
  // Play the serenade
  playSerenade();
  return 0;
}