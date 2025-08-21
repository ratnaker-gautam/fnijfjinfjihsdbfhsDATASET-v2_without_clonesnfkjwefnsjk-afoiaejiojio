//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: retro
// Retro Event Logger v1.0
// Compiled on Dec 22, 1995

#include <stdio.h>
#include <string.h>
#include <time.h>

// Define the maximum number of events to store
#define EVENT_CAPacity 100

// Define the event structure
typedef struct {
  int time;  // Time of event in seconds
  char text[50]; // Text of the event
} Event;

// Global event array
Event events[EVENT_CAPacity];

// Function to log an event
void logEvent(const char* text) {
  // Find the next available slot in the event array
  int i = 0;
  while (i < EVENT_CAPacity && events[i].time != 0) i++;

  // If no slots available, discard the oldest event
  if (i == EVENT_CAPacity) {
    events[0].time = 0;
    memset(events[0].text, 0, sizeof(events[0].text));
  }

  // Log the new event
  events[i].time = time(NULL);
  strcpy(events[i].text, text);
}

// Function to print the events
void printEvents() {
  // Clear the screen
  system("cls");

  // Print the events, one per line
  for (int i = 0; i < EVENT_CAPacity; i++) {
    if (events[i].time != 0) {
      printf("%4d:%s\n", events[i].time, events[i].text);
    }
  }

  // Flash the cursor
  printf("\033[5;37m");
  system("pause");
  printf("\033[0m");
}

int main() {
  // Initialize the event array
  for (int i = 0; i < EVENT_CAPacity; i++) {
    events[i].time = 0;
    memset(events[i].text, 0, sizeof(events[i].text));
  }

  // Main event loop
  while (1) {
    // Wait for a key press
    system("pause");

    // Check if any keys were pressed
    if (getch() != 0) {
      // Log the key press
      logEvent("Key pressed: ");
      logEvent(getch() == 27 ? "Escape" : getch() == 13 ? "Enter" : "Unknown");
    }

    // Print the events
    printEvents();
  }

  return 0;
}