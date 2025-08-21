//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 6969
#define BACKLOG 5

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sockfd, BACKLOG) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept connections
  int connfd;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  while ((connfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) != -1) {
    // Handle the connection
    char buffer[1024];
    while (1) {
      memset(buffer, 0, sizeof(buffer));
      int n = read(connfd, buffer, sizeof(buffer));
      if (n == 0) {
        close(connfd);
        break;
      } else if (n == -1) {
        perror("read");
        close(connfd);
        break;
      } else {
        printf("Received: %s", buffer);
        memset(buffer, 0, sizeof(buffer));
        scanf("%s", buffer);
        write(connfd, buffer, strlen(buffer));
      }
    }
  }

  // Close the socket
  close(sockfd);

  return 0;
}