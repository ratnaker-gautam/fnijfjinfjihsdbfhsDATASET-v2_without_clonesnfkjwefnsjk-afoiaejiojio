//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CLIENTS 1024

int main(int argc, char *argv[]) {
  int sockfd, clientfd;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[1024];
  int port, i;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Create the socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr(argv[1]);
  server.sin_port = htons(1234);

  // Bind the socket to the address and port
  if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, MAX_CLIENTS) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  // Loop forever to accept and serve connections
  while (1) {
    // Accept an incoming connection
    if ((clientfd = accept(sockfd, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("accept failed");
      continue;
    }

    // Get the client's IP address and port
    port = ntohs(client.sin_port);
    inet_pton(AF_INET, &client.sin_addr, buffer);

    // Print the client's IP address and port
    printf("Client connected from IP address %s port %d\n", buffer, port);

    // Read data from the client
    read(clientfd, buffer, 1024);

    // Send a response back to the client
    send(clientfd, "Hello, client!", 13, 0);

    // Close the client socket
    close(clientfd);
  }

  // Close the server socket
  close(sockfd);

  return 0;
}