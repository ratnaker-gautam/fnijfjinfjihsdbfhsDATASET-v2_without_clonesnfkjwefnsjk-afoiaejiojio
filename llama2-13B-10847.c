//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  int sock, port;
  struct sockaddr_in server;
  char buffer[1024];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(0);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, PORT_RANGE) < 0) {
    perror("listening failed");
    exit(1);
  }

  printf("Scanning ports...\n");

  while (1) {
    // Accept an incoming connection
    sock = accept(sock, NULL, NULL);
    if (sock < 0) {
      perror("accept failed");
      exit(1);
    }

    // Get the client's address and port
    getpeername(sock, (struct sockaddr *)&server, NULL);
    port = ntohs(server.sin_port);

    // Print the client's address and port
    printf("Client connected from %s on port %d\n",
           inet_ntoa(server.sin_addr), port);

    // Send a hello message
    send(sock, "Hello, client!", 13, 0);

    // Receive a response
    recv(sock, buffer, 1024, 0);

    // Print the response
    printf("Client said: %s\n", buffer);

    // Close the connection
    close(sock);
  }

  return 0;
}