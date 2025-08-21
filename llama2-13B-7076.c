//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, new_sock, valread, valwrite;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(struct sockaddr_in);
  char buffer[BUFFER_SIZE];

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number for the server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8888);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server.sin_port);

  // Accept an incoming connection
  new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
  if (new_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client IP address %s and port %d...\n",
         inet_ntoa(client.sin_addr), ntohs(client.sin_port));

  // Read and write data to the client
  while (1) {
    valread = read(new_sock, buffer, BUFFER_SIZE);
    if (valread < 0) {
      perror("Read failed");
      exit(EXIT_FAILURE);
    }

    printf("Server received message: %s\n", buffer);

    // Send a response back to the client
    valwrite = write(new_sock, "Hello, client!", 13);
    if (valwrite < 0) {
      perror("Write failed");
      exit(EXIT_FAILURE);
    }

    printf("Server sent response to client\n");
  }

  return 0;
}