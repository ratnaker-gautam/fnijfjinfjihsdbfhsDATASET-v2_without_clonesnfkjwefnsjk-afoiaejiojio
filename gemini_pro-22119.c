//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h> 

#define PORT 5555 
#define MAX_SIZE 1024 

// Function to set the light to a specific brightness level
void set_brightness(int brightness) {
  // Create a socket and connect to the light controller
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send the brightness level to the light controller
  char buffer[MAX_SIZE];
  sprintf(buffer, "set_brightness %d", brightness);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("Error sending data");
    exit(1);
  }

  // Close the socket
  close(sockfd);
}

// Function to turn the light on or off
void set_state(int state) {
  // Create a socket and connect to the light controller
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send the state to the light controller
  char buffer[MAX_SIZE];
  sprintf(buffer, "set_state %d", state);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("Error sending data");
    exit(1);
  }

  // Close the socket
  close(sockfd);
}

// Function to get the current state of the light
int get_state() {
  // Create a socket and connect to the light controller
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send a request for the state of the light
  char buffer[MAX_SIZE];
  strcpy(buffer, "get_state");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("Error sending data");
    exit(1);
  }

  // Receive the state of the light
  if (recv(sockfd, buffer, MAX_SIZE, 0) < 0) {
    perror("Error receiving data");
    exit(1);
  }

  // Close the socket
  close(sockfd);

  // Return the state of the light
  return atoi(buffer);
}

// Function to get the current brightness level of the light
int get_brightness() {
  // Create a socket and connect to the light controller
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send a request for the brightness level of the light
  char buffer[MAX_SIZE];
  strcpy(buffer, "get_brightness");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("Error sending data");
    exit(1);
  }

  // Receive the brightness level of the light
  if (recv(sockfd, buffer, MAX_SIZE, 0) < 0) {
    perror("Error receiving data");
    exit(1);
  }

  // Close the socket
  close(sockfd);

  // Return the brightness level of the light
  return atoi(buffer);
}

// Main function
int main() {
  // Set the brightness level of the light to 50%
  set_brightness(50);

  // Turn the light on
  set_state(1);

  // Get the current state of the light
  int state = get_state();
  printf("The light is currently %s\n", state ? "on" : "off");

  // Get the current brightness level of the light
  int brightness = get_brightness();
  printf("The brightness level of the light is currently %d%%\n", brightness);

  return 0;
}