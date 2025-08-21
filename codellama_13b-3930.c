//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/syslog.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define BUF_SIZE 1024
#define PORT 514
#define MAX_CLIENTS 10

int main() {
  int sockfd, new_sockfd, client_len, client_fd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[BUF_SIZE];
  char message[BUF_SIZE];
  char client_ip[INET_ADDRSTRLEN];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Setup the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, MAX_CLIENTS);

  // Accept incoming connections
  client_len = sizeof(client_addr);
  client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
  if (client_fd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Get the client IP address
  inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);

  // Read from the client
  while (1) {
    int bytes_read = recv(client_fd, buffer, BUF_SIZE, 0);
    if (bytes_read < 0) {
      perror("Error reading from client");
      break;
    }
    if (bytes_read == 0) {
      printf("Client disconnected\n");
      break;
    }

    // Log the message to the system log
    snprintf(message, BUF_SIZE, "%s: %s", client_ip, buffer);
    syslog(LOG_INFO, message);

    // Echo the message back to the client
    send(client_fd, buffer, bytes_read, 0);
  }

  // Close the socket
  close(client_fd);
  close(sockfd);

  return 0;
}