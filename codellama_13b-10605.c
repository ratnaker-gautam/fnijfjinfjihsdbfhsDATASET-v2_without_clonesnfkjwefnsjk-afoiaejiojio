//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define PORT 8080
#define MAX_CONNECTIONS 5

int main(int argc, char *argv[]) {
  int sock, new_sock, valread;
  struct sockaddr_in address;
  struct sockaddr_in client_address;
  int addrlen = sizeof(address);
  char buffer[BUF_SIZE];
  char *hello = "Hello from server";

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Initialize address/port
  memset(&address, 0, sizeof(address));
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Bind the socket to the address
  if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CONNECTIONS) < 0) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  while (1) {
    printf("Waiting for incoming connections...\n");

    // Accept an incoming connection
    new_sock = accept(sock, (struct sockaddr *)&client_address, &addrlen);
    if (new_sock < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client %s:%d\n",
      inet_ntoa(client_address.sin_addr),
      ntohs(client_address.sin_port));

    // Read incoming data from the client
    valread = read(new_sock, buffer, BUF_SIZE);
    if (valread < 0) {
      perror("Read failed");
      exit(EXIT_FAILURE);
    }

    printf("Received message from client: %s\n", buffer);

    // Send a message back to the client
    send(new_sock, hello, strlen(hello), 0);
    printf("Message sent to client: %s\n", hello);

    // Close the connection
    close(new_sock);
  }

  return 0;
}