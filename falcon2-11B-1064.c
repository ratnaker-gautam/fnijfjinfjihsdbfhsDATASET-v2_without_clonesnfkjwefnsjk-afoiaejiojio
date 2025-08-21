//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <netinet/ip.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  // Create a TCP socket
  int sockfd;
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Allow the socket to receive incoming connections
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
    perror("Error setting socket option");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to a specific IP address and port
  struct sockaddr_in serv_addr;
  bzero(&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(8080);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections and handle them
  while (1) {
    int clientfd;
    if ((clientfd = accept(sockfd, NULL, NULL)) < 0) {
      perror("Error accepting connection");
      exit(EXIT_FAILURE);
    }

    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    if (getsockname(clientfd, (struct sockaddr *)&client_addr, &client_addr_len) < 0) {
      perror("Error getting client address");
      exit(EXIT_FAILURE);
    }

    if (client_addr.sin_addr.s_addr == INADDR_ANY) {
      // Incoming connection from localhost
      if (client_addr.sin_addr.s_addr == INADDR_ANY) {
        // Allow all incoming packets from localhost
        printf("Incoming packet from localhost: %s\n", inet_ntoa(client_addr.sin_addr));
      } else {
        // Block incoming packets from localhost
        printf("Blocking incoming packet from localhost: %s\n", inet_ntoa(client_addr.sin_addr));
        close(clientfd);
        continue;
      }
    } else {
      // Incoming connection from remote IP address
      if (client_addr.sin_addr.s_addr == INADDR_LOOPBACK) {
        // Allow all incoming packets from loopback address
        printf("Incoming packet from loopback address: %s\n", inet_ntoa(client_addr.sin_addr));
      } else {
        // Block incoming packets from remote IP address
        printf("Blocking incoming packet from remote IP address: %s\n", inet_ntoa(client_addr.sin_addr));
        close(clientfd);
        continue;
      }
    }

    // Handle the incoming packet
    char buffer[1024];
    int n = recv(clientfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
      perror("Error receiving packet");
      exit(EXIT_FAILURE);
    }
    printf("Received packet: %s\n", buffer);
    close(clientfd);
  }

  close(sockfd);
  return 0;
}