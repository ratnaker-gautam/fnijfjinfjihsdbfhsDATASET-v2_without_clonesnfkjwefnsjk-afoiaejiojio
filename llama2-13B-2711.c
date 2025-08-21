//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT_RANGE 1024

int main() {
  int sock, port;
  struct sockaddr_in server;
  char buffer[256];

  // Initialize the socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  port = 0;

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  // Loop to handle incoming connections
  while (1) {
    // Accept an incoming connection
    if ((port = accept(sock, NULL, NULL)) < 0) {
      perror("Accept failed");
      continue;
    }

    // Get the address and port number of the connected client
    getpeername(port, (struct sockaddr *)&server, sizeof(server));

    // Print the address and port number of the connected client
    printf("Connection from %s:%d\n", inet_ntoa(server.sin_addr), ntohs(server.sin_port));

    // Read data from the client
    read(port, buffer, 256);

    // Print the received data
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, surprise!";
    send(port, message, strlen(message), 0);

    // Close the connection
    close(port);
  }

  return 0;
}