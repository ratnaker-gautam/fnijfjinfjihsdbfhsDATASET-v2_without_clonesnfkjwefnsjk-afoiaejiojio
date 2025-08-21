//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // 1024-65535

int main(void) {
  int sock, port, i;
  struct sockaddr_in server_addr;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  port = getpid() % PORT_RANGE;
  server_addr.sin_port = htons(port);

  // Bind the socket
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Listening on port %d...\n", port);

  for (i = 0; i < PORT_RANGE; i++) {
    // Scan a port and print the results
    if ((sock = accept(sock, NULL, NULL)) < 0) {
      perror("Accept failed");
      continue;
    }

    // Get the IP address and port number of the connected client
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client_addr;
    getpeername(sock, (struct sockaddr *)&client_addr, &client_len);

    // Print the results
    printf("Connection from %s on port %d\n",
           inet_ntoa(client_addr.sin_addr),
           ntohs(client_addr.sin_port));

    // Close the socket
    close(sock);
  }

  // Close the listening socket
  close(sock);

  return 0;
}