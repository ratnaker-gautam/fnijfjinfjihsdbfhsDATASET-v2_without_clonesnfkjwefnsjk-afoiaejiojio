//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PROXY_PORT 8080
#define MAX_CONNECTIONS 10

int main() {
  int listenfd, connfd, maxfd;
  fd_set readfds;

  // Create the listening socket
  listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the listening socket to be reusable
  int reuseaddr = 1;
  if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr)) == -1) {
    perror("setsockopt");
    exit(1);
  }

  // Bind the listening socket to the proxy port
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PROXY_PORT);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(listenfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for connections on the listening socket
  if (listen(listenfd, MAX_CONNECTIONS) == -1) {
    perror("listen");
    exit(1);
  }

  // Initialize the file descriptor set
  FD_ZERO(&readfds);
  FD_SET(listenfd, &readfds);
  maxfd = listenfd;

  // Loop forever, waiting for connections and handling them
  while (1) {
    // Select the ready file descriptors
    fd_set tempfds = readfds;
    if (select(maxfd + 1, &tempfds, NULL, NULL, NULL) == -1) {
      perror("select");
      exit(1);
    }

    // Handle each ready file descriptor
    for (int i = 0; i <= maxfd; i++) {
      if (FD_ISSET(i, &tempfds)) {
        // If the listening socket is ready, accept a new connection
        if (i == listenfd) {
          connfd = accept(listenfd, NULL, NULL);
          if (connfd == -1) {
            perror("accept");
            exit(1);
          }

          // Add the new connection to the file descriptor set
          FD_SET(connfd, &readfds);
          if (connfd > maxfd) {
            maxfd = connfd;
          }
        } else {
          // If a client socket is ready, handle the client request
          char buf[1024];
          int nbytes = recv(i, buf, sizeof(buf), 0);
          if (nbytes == -1) {
            perror("recv");
            exit(1);
          } else if (nbytes == 0) {
            // The client closed the connection
            close(i);
            FD_CLR(i, &readfds);
            continue;
          }

          // Parse the client request
          char *method = strtok(buf, " ");
          char *path = strtok(NULL, " ");
          char *version = strtok(NULL, "\r\n");

          // Check if the client request is a valid HTTP request
          if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            // Send a 400 Bad Request response
            char response[] = "HTTP/1.1 400 Bad Request\r\n\r\n";
            send(i, response, strlen(response), 0);
            close(i);
            FD_CLR(i, &readfds);
            continue;
          }

          // Send the client request to the remote server
          struct sockaddr_in server_addr;
          server_addr.sin_family = AF_INET;
          server_addr.sin_port = htons(80);
          inet_pton(AF_INET, path + 7, &server_addr.sin_addr.s_addr);
          int serverfd = socket(AF_INET, SOCK_STREAM, 0);
          if (serverfd == -1) {
            perror("socket");
            exit(1);
          }

          if (connect(serverfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("connect");
            exit(1);
          }
          send(serverfd, buf, strlen(buf), 0);

          // Receive the response from the remote server
          char response[1024];
          nbytes = recv(serverfd, response, sizeof(response), 0);
          if (nbytes == -1) {
            perror("recv");
            exit(1);
          } else if (nbytes == 0) {
            // The remote server closed the connection
            close(serverfd);
            close(i);
            FD_CLR(i, &readfds);
            continue;
          }

          // Send the response to the client
          send(i, response, strlen(response), 0);
          close(serverfd);
          close(i);
          FD_CLR(i, &readfds);
        }
      }
    }
  }

  // Close the listening socket
  close(listenfd);

  return 0;
}