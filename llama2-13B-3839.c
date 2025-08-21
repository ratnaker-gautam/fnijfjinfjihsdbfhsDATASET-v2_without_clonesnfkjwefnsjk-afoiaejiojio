//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // scan ports from 1024 to 65535

int main(void) {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // any port
  server_addr.sin_addr.s_addr = INADDR_ANY; // any IP

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for incoming connections...\n");

  // Scan for available ports
  for (port = 1; port < PORT_RANGE; port++) {
    // Create a socket for the port
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("Socket creation failed");
      continue;
    }

    // Connect to the port
    struct sockaddr_in client_addr;
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(port);
    client_addr.sin_addr.s_addr = INADDR_ANY;
    if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("Connecting failed");
      close(client_sock);
      continue;
    }

    // Send a happy message
    char *message = "Hello, dear port! 😊 How are you doing today?";
    send(client_sock, message, strlen(message), 0);

    // Receive a response (if any)
    recv(client_sock, buffer, 256, 0);

    // Print the response (if any)
    if (buffer[0] != '\0') {
      printf("Received message from %d: %s\n", port, buffer);
    }

    // Close the socket
    close(client_sock);
  }

  // Close the listening socket
  close(sock);

  return 0;
}