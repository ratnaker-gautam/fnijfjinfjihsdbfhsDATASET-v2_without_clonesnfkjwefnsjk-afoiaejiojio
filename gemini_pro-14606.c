//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUF 1024

int main() {
  int listenfd, connfd;
  struct sockaddr_in servaddr, cliaddr;

  // Create a TCP listening socket
  if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    exit(1);
  }

  // Set the listening socket options
  setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int));

  // Bind the listening socket to the specified IP address and port
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(8080);
  if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Mark the listening socket as passive
  if (listen(listenfd, 10) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept incoming connections
  while (1) {
    socklen_t cliaddr_len = sizeof(cliaddr);
    if ((connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &cliaddr_len)) == -1) {
      perror("accept");
      continue;
    }

    // Handle the incoming connection
    handle_connection(connfd);
  }

  // Close the listening socket
  close(listenfd);

  return 0;
}

void handle_connection(int connfd) {
  char buf[MAX_BUF];
  int n;

  // Read the request from the client
  if ((n = read(connfd, buf, MAX_BUF - 1)) == -1) {
    perror("read");
    close(connfd);
    return;
  }
  buf[n] = '\0';

  // Parse the request
  char *method, *path, *version;
  if (sscanf(buf, "%s %s %s", method, path, version) != 3) {
    printf("Invalid request: %s\n", buf);
    close(connfd);
    return;
  }

  // Forward the request to the remote server
  int sockfd;
  struct sockaddr_in remote_servaddr;
  char *host, *port;

  // Parse the Host and Port headers
  if ((host = strstr(buf, "Host:")) != NULL) {
    host += 6;
    port = strchr(host, ':');
    if (port == NULL) {
      port = "80";
    } else {
      *port = '\0';
      port += 1;
    }
  } else {
    printf("Missing Host header: %s\n", buf);
    close(connfd);
    return;
  }

  // Create a TCP socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    close(connfd);
    return;
  }

  // Set the remote server options
  memset(&remote_servaddr, 0, sizeof(remote_servaddr));
  remote_servaddr.sin_family = AF_INET;
  remote_servaddr.sin_addr.s_addr = inet_addr(host);
  remote_servaddr.sin_port = htons(atoi(port));

  // Connect to the remote server
  if (connect(sockfd, (struct sockaddr *)&remote_servaddr, sizeof(remote_servaddr)) == -1) {
    perror("connect");
    close(sockfd);
    close(connfd);
    return;
  }

  // Send the request to the remote server
  if (write(sockfd, buf, n) == -1) {
    perror("write");
    close(sockfd);
    close(connfd);
    return;
  }

  // Read the response from the remote server
  char response[MAX_BUF];
  int m;

  if ((m = read(sockfd, response, MAX_BUF - 1)) == -1) {
    perror("read");
    close(sockfd);
    close(connfd);
    return;
  }
  response[m] = '\0';

  // Send the response to the client
  if (write(connfd, response, m) == -1) {
    perror("write");
    close(sockfd);
    close(connfd);
    return;
  }

  // Close the connection to the client and the remote server
  close(sockfd);
  close(connfd);
}