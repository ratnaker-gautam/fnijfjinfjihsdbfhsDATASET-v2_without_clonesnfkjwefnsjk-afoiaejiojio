//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NUMBER_OF_TRACKS 10

typedef struct Track {
  char name[50];
  int target_heart_rate;
  int current_heart_rate;
  int duration;
} Track;

Track tracks[MAX_NUMBER_OF_TRACKS];

void initializeTracks() {
  for (int i = 0; i < MAX_NUMBER_OF_TRACKS; i++) {
    tracks[i].name[0] = '\0';
    tracks[i].target_heart_rate = 0;
    tracks[i].current_heart_rate = 0;
    tracks[i].duration = 0;
  }
}

void addTrack(char *name, int target_heart_rate, int duration) {
  for (int i = 0; i < MAX_NUMBER_OF_TRACKS; i++) {
    if (tracks[i].name[0] == '\0') {
      strcpy(tracks[i].name, name);
      tracks[i].target_heart_rate = target_heart_rate;
      tracks[i].duration = duration;
      return;
    }
  }

  printf("Error: Maximum number of tracks reached.\n");
}

void startTrack(char *name) {
  for (int i = 0; i < MAX_NUMBER_OF_TRACKS; i++) {
    if (strcmp(tracks[i].name, name) == 0) {
      tracks[i].current_heart_rate = 80;
      printf("Starting track: %s, current heart rate: %d\n", tracks[i].name, tracks[i].current_heart_rate);
      return;
    }
  }

  printf("Error: Track not found.\n");
}

void updateHeartRate(int heart_rate) {
  for (int i = 0; i < MAX_NUMBER_OF_TRACKS; i++) {
    if (tracks[i].current_heart_rate) {
      tracks[i].current_heart_rate = heart_rate;
      printf("Updated heart rate for track %s to: %d\n", tracks[i].name, tracks[i].current_heart_rate);
    }
  }
}

int main() {
  initializeTracks();

  addTrack("Cardio", 120, 30);
  addTrack("Strength Training", 140, 20);

  startTrack("Cardio");
  updateHeartRate(85);
  updateHeartRate(90);

  startTrack("Strength Training");
  updateHeartRate(100);
  updateHeartRate(95);

  return 0;
}