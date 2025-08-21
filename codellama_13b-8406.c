//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sockfd, new_sockfd, portno, n;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUFFER_SIZE];

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set address and port number
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d\n", PORT);

  while (1) {
    // Accept incoming connection
    new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (new_sockfd < 0) {
      perror("accept failed");
      exit(1);
    }

    printf("Client connected: %s\n", inet_ntoa(client_addr.sin_addr));

    // Receive data from client
    n = read(new_sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
      perror("read failed");
      exit(1);
    }
    buffer[n] = '\0';
    printf("Client message: %s\n", buffer);

    // Send data to client
    n = write(new_sockfd, "Hello, client!", 13);
    if (n < 0) {
      perror("write failed");
      exit(1);
    }

    // Close connection
    close(new_sockfd);
  }

  return 0;
}