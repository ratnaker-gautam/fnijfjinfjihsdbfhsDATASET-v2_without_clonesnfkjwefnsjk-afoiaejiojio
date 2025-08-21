//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Cyberpunk
// Welcome to Night City, where data flows like neon through the streets.
// Let's jack into the cyberweb and explore a TCP/IP adventure.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Our primary interface to the cybernet.
int main() {
  // Step 1: Establish communication.
  int socket_id = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_id == -1) {
    printf("Failed to establish a connection.\n");
    return EXIT_FAILURE;
  }

  // Configure the target destination.
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(1337); // Port 1337: The elite hacker's playground.
  if (inet_pton(AF_INET, "192.168.0.1", &server_address.sin_addr) != 1) {
    printf("Invalid IP address.\n");
    return EXIT_FAILURE;
  }

  // Step 2: Connect to the server.
  if (connect(socket_id, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
    printf("Connection failed. Check your firewall or network settings.\n");
    return EXIT_FAILURE;
  }

  // Step 3: Send and receive data.
  char send_buffer[1024];
  char receive_buffer[1024];

  // Enter our data loop.
  while (1) {
    // Prepare our message.
    printf("Enter your command (or 'exit' to leave the cybernet): ");
    fgets(send_buffer, sizeof(send_buffer), stdin);
    if (strcmp(send_buffer, "exit\n") == 0) {
      break; // Exit loop on 'exit' command.
    }

    // Send the message to the server.
    if (send(socket_id, send_buffer, strlen(send_buffer), 0) == -1) {
      printf("Failed to send data. Connection lost.\n");
      return EXIT_FAILURE;
    }

    // Receive data from the server.
    if (recv(socket_id, receive_buffer, sizeof(receive_buffer), 0) == -1) {
      printf("Failed to receive data. Connection lost.\n");
      return EXIT_FAILURE;
    }

    // Display the received data.
    printf("Received data: %s", receive_buffer);
  }

  // Step 4: Graceful exit.
  close(socket_id);
  printf("Connection terminated. Exiting the cybernet.\n");
  return EXIT_SUCCESS;
}