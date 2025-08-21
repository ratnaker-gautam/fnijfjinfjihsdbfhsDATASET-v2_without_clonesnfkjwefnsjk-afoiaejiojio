//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of events to store in the buffer
#define MAX_EVENTS 100

// Define the structure of an event
typedef struct {
  char *event_type;
  char *src_ip;
  char *dst_ip;
  int port;
  char *timestamp;
} event_t;

// Define the buffer that will store the events
event_t event_buffer[MAX_EVENTS];

// Define the current index of the buffer
int event_index = 0;

// Define the function that will add an event to the buffer
void add_event(char *event_type, char *src_ip, char *dst_ip, int port, char *timestamp) {
  // Check if the buffer is full
  if (event_index >= MAX_EVENTS) {
    // If the buffer is full, shift the events to the left by one
    for (int i = 0; i < MAX_EVENTS - 1; i++) {
      event_buffer[i] = event_buffer[i + 1];
    }
    // Decrement the event index by one
    event_index--;
  }

  // Add the new event to the buffer
  event_buffer[event_index].event_type = event_type;
  event_buffer[event_index].src_ip = src_ip;
  event_buffer[event_index].dst_ip = dst_ip;
  event_buffer[event_index].port = port;
  event_buffer[event_index].timestamp = timestamp;

  // Increment the event index by one
  event_index++;
}

// Define the function that will print the events in the buffer
void print_events() {
  // Iterate over the events in the buffer
  for (int i = 0; i < event_index; i++) {
    // Print the event
    printf("%s %s %s %d %s\n", event_buffer[i].event_type, event_buffer[i].src_ip, event_buffer[i].dst_ip, event_buffer[i].port, event_buffer[i].timestamp);
  }
}

// Define the main function
int main() {
  // Add some events to the buffer
  add_event("LOGIN", "192.168.1.1", "192.168.1.2", 22, "2022-01-01 00:00:00");
  add_event("LOGOUT", "192.168.1.2", "192.168.1.1", 22, "2022-01-01 00:00:01");
  add_event("DENIED", "192.168.1.3", "192.168.1.1", 22, "2022-01-01 00:00:02");

  // Print the events in the buffer
  print_events();

  return 0;
}