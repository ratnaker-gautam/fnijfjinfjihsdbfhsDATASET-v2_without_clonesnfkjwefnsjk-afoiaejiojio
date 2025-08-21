//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  // Declare a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address family and port number
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0), // any available port
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, PORT_RANGE) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for incoming connections...\n");

  // Loop indefinitely to handle incoming connections
  while (1) {
    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    // Print the IP address and port number of the client
    printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Close the client socket
    close(client_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}