//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char **argv) {
  int sockfd, newsockfd, valread;
  struct sockaddr_in serv_addr, cli_addr;
  int addrlen = sizeof(cli_addr);
  char buffer[1024] = {0};
  char *hello = "Hello from server\n";

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt failed");
    exit(EXIT_FAILURE);
  }

  // Initialize the server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection
  if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen)) < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  // Send a greeting to the client
  send(newsockfd, hello, strlen(hello), 0);

  // Receive a message from the client
  valread = read(newsockfd, buffer, 1024);

  // Print the message from the client
  printf("Client: %s", buffer);

  // Close the connection
  close(newsockfd);

  return 0;
}