//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: future-proof
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <poll.h>

#define MAX_CONNECTIONS 100
#define MAX_BUFFER_SIZE 1024

typedef struct {
  int sockfd;
  struct sockaddr_in addr;
  char buffer[MAX_BUFFER_SIZE];
  int bytes_received;
  time_t last_received;
} connection_t;

connection_t connections[MAX_CONNECTIONS];

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the socket to non-blocking
  int flags = fcntl(sockfd, F_GETFL, 0);
  if (flags == -1) {
    perror("fcntl");
    exit(1);
  }
  flags |= O_NONBLOCK;
  if (fcntl(sockfd, F_SETFL, flags) == -1) {
    perror("fcntl");
    exit(1);
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(1234);
  if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, MAX_CONNECTIONS) == -1) {
    perror("listen");
    exit(1);
  }

  // Set up the pollfd array
  struct pollfd pollfds[MAX_CONNECTIONS + 1];
  pollfds[0].fd = sockfd;
  pollfds[0].events = POLLIN;
  for (int i = 1; i <= MAX_CONNECTIONS; i++) {
    pollfds[i].fd = -1;
    pollfds[i].events = 0;
  }

  // Main loop
  while (1) {
    // Poll for events
    int ret = poll(pollfds, MAX_CONNECTIONS + 1, -1);
    if (ret == -1) {
      perror("poll");
      exit(1);
    }

    // Check for new connections
    if (pollfds[0].revents & POLLIN) {
      // Accept the new connection
      struct sockaddr_in addr;
      socklen_t addrlen = sizeof(addr);
      int newsockfd = accept(sockfd, (struct sockaddr *) &addr, &addrlen);
      if (newsockfd == -1) {
        perror("accept");
        exit(1);
      }

      // Set the new socket to non-blocking
      flags = fcntl(newsockfd, F_GETFL, 0);
      if (flags == -1) {
        perror("fcntl");
        exit(1);
      }
      flags |= O_NONBLOCK;
      if (fcntl(newsockfd, F_SETFL, flags) == -1) {
        perror("fcntl");
        exit(1);
      }

      // Add the new connection to the pollfd array
      for (int i = 1; i <= MAX_CONNECTIONS; i++) {
        if (pollfds[i].fd == -1) {
          pollfds[i].fd = newsockfd;
          pollfds[i].events = POLLIN;
          break;
        }
      }
    }

    // Check for data on existing connections
    for (int i = 1; i <= MAX_CONNECTIONS; i++) {
      if (pollfds[i].fd != -1) {
        if (pollfds[i].revents & POLLIN) {
          // Read data from the connection
          int bytes_received = recv(pollfds[i].fd, connections[i].buffer, MAX_BUFFER_SIZE, 0);
          if (bytes_received == -1) {
            perror("recv");
            close(pollfds[i].fd);
            pollfds[i].fd = -1;
          } else if (bytes_received == 0) {
            // The connection has been closed
            close(pollfds[i].fd);
            pollfds[i].fd = -1;
          } else {
            // Update the connection's last received time
            connections[i].bytes_received += bytes_received;
            connections[i].last_received = time(NULL);
          }
        }
      }
    }

    // Check for timed out connections
    time_t now = time(NULL);
    for (int i = 1; i <= MAX_CONNECTIONS; i++) {
      if (pollfds[i].fd != -1 && now - connections[i].last_received > 10) {
        // The connection has timed out
        close(pollfds[i].fd);
        pollfds[i].fd = -1;
      }
    }
  }
}