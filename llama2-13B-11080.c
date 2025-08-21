//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 64

int main() {
  int sock, port, host_len;
  struct sockaddr_in server_addr;
  char *host_name;

  // Initialize socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080); // Replace with your desired port
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Bind socket to address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", server_addr.sin_port);

  // Accept incoming connection
  while (1) {
    // Create a new socket for the incoming connection
    sock = accept(sock, NULL, NULL);
    if (sock < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    // Print the client's IP address and port number
    host_len = sizeof(server_addr.sin_addr);
    getpeername(sock, (struct sockaddr *)&server_addr, &host_len);
    printf("Connection from %s on port %d\n", inet_ntoa(server_addr.sin_addr),
           ntohs(server_addr.sin_port));

    // Close the incoming socket
    close(sock);
  }

  // Close the listening socket
  close(sock);

  return 0;
}