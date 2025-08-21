//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: irregular
/*
 * Unique C Chat Server Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFSIZE 1024
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
  int sockfd, new_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUFSIZE];
  int num_clients = 0;

  /* Create socket and bind to port */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);
  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  /* Listen for incoming connections */
  listen(sockfd, MAX_CLIENTS);

  /* Accept incoming connections */
  while (num_clients < MAX_CLIENTS) {
    new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (new_fd == -1) {
      perror("Error accepting connection");
      continue;
    }
    num_clients++;

    /* Read and write to client */
    while (1) {
      if (read(new_fd, buffer, BUFSIZE) == -1) {
        perror("Error reading from client");
        break;
      }
      printf("Received from client: %s", buffer);
      if (strcmp(buffer, "exit") == 0) {
        printf("Client disconnected");
        break;
      }
      if (write(new_fd, "Hello, client!", 13) == -1) {
        perror("Error writing to client");
        break;
      }
    }
    close(new_fd);
    num_clients--;
  }

  return 0;
}