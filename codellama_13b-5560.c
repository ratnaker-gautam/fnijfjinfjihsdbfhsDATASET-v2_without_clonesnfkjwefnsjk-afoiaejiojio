//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <sys/time.h>

#define PORT 80
#define MAX_CLIENTS 10
#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
  int sockfd, new_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t sin_size;
  char buffer[MAX_BUFFER];

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <port>\n", argv[0]);
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd == -1) {
    perror("Socket creation failed");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Bind failed");
    exit(1);
  }

  if (listen(sockfd, MAX_CLIENTS) == -1) {
    perror("Listen failed");
    exit(1);
  }

  printf("Server started on port %d\n", PORT);

  while (1) {
    sin_size = sizeof(client_addr);
    new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &sin_size);

    if (new_fd == -1) {
      perror("Accept failed");
      exit(1);
    }

    printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    while (1) {
      int n = recv(new_fd, buffer, MAX_BUFFER, 0);

      if (n == -1) {
        perror("Receive failed");
        break;
      }

      if (n == 0) {
        printf("Client closed connection\n");
        break;
      }

      printf("Received %d bytes\n", n);
      printf("Message: %s\n", buffer);

      if (strcmp(buffer, "exit") == 0) {
        printf("Client requested exit\n");
        break;
      }
    }

    close(new_fd);
    printf("Connection closed\n");
  }

  close(sockfd);
  return 0;
}