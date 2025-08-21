//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];
  int len;

  // Initialize the socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set the address and port of the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(0);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  // Loop to listen for incoming connections
  while (1) {
    // Accept an incoming connection
    if ((port = accept(sock, NULL, NULL)) < 0) {
      perror("Accept failed");
      continue;
    }

    // Print the address and port of the connected client
    printf("Connection from %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    // Read data from the client
    len = recv(port, buffer, 256, 0);
    if (len < 0) {
      perror("Read failed");
      continue;
    }

    // Print the data received from the client
    printf("Received data: %s\n", buffer);

    // Send a response back to the client
    send(port, "Hello, client!", 13, 0);

    // Close the connection
    close(port);
  }

  // Close the socket
  close(sock);

  return 0;
}