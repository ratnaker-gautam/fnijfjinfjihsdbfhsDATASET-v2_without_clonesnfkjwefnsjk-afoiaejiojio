//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 5555
#define BUFFER_SIZE 1024

int main() {
  // Create a socket for communication.
  int sock = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock < 0) {
    perror("Could not create socket");
    return -1;
  }

  // Set up the server address.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Main control loop.
  while (1) {
    // Get user input.
    char buffer[BUFFER_SIZE];
    printf("Enter a command (up, down, left, right, forward, backward, hover, land, takeoff, quit): ");
    fgets(buffer, BUFFER_SIZE, stdin);

    // Send the command to the drone.
    int sent = sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *) &server_addr, sizeof(server_addr));
    if (sent < 0) {
      perror("Could not send data");
      continue;
    }

    // Receive a response from the drone.
    char response[BUFFER_SIZE];
    socklen_t response_len = sizeof(server_addr);
    int received = recvfrom(sock, response, BUFFER_SIZE, 0, (struct sockaddr *) &server_addr, &response_len);
    if (received < 0) {
      perror("Could not receive data");
      continue;
    }

    // Print the response.
    printf("Response from drone: %s", response);
  }

  // Close the socket.
  close(sock);

  return 0;
}