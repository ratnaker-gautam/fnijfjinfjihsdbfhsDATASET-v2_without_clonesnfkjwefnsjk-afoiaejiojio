//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void serve_forever(int sock) {
  int client_address_len = sizeof(struct sockaddr_in);
  struct sockaddr_in client_address;
  socklen_t client_address_len_sock = (socklen_t)client_address_len;
  char buffer[BUFFER_SIZE];

  while (1) {
    printf("Listening for incoming connections...\n");

    // Accept an incoming connection
    if ((listen(sock, 3) < 0) || (accept(sock, (struct sockaddr *)&client_address, &client_address_len_sock) < 0)) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    read(sock, buffer, BUFFER_SIZE);
    printf("Received request: %s\n", buffer);

    // Recursively serve the client's request
    serve_forever(sock);

    // Close the connection
    close(sock);
  }
}

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

  if (bind(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  serve_forever(sock);

  close(sock);

  return 0;
}