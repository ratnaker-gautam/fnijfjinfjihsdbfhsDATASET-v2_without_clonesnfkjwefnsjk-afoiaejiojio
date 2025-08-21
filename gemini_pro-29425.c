//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define HTTP_PROXY_PORT 8080

int main() {

  int listen_fd, conn_fd, client_fd;
  struct sockaddr_in listen_addr, conn_addr, client_addr;
  socklen_t conn_len, client_len;
  char buffer[1024], request[1024], response[1024];

  // Create the listening socket
  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the listening address
  memset(&listen_addr, 0, sizeof(listen_addr));
  listen_addr.sin_family = AF_INET;
  listen_addr.sin_addr.s_addr = INADDR_ANY;
  listen_addr.sin_port = htons(HTTP_PROXY_PORT);

  // Bind the listening socket to the address
  if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Start listening for connections
  if (listen(listen_fd, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accept a connection from a client
    conn_len = sizeof(conn_addr);
    conn_fd = accept(listen_fd, (struct sockaddr *)&conn_addr, &conn_len);
    if (conn_fd == -1) {
      perror("accept");
      continue;
    }

    // Read the request from the client
    memset(request, 0, sizeof(request));
    if (read(conn_fd, request, sizeof(request)) == -1) {
      perror("read");
      close(conn_fd);
      continue;
    }

    // Parse the request to get the target host and port
    char *host = strtok(request, " ");
    char *port = strtok(NULL, " ");

    // Create a socket to connect to the target host
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd == -1) {
      perror("socket");
      close(conn_fd);
      continue;
    }

    // Look up the IP address of the target host
    struct hostent *host_entry = gethostbyname(host);
    if (host_entry == NULL) {
      perror("gethostbyname");
      close(conn_fd);
      close(client_fd);
      continue;
    }

    // Set up the target address
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = inet_addr(inet_ntoa(*((struct in_addr *)host_entry->h_addr)));
    client_addr.sin_port = htons(atoi(port));

    // Connect to the target host
    if (connect(client_fd, (struct sockaddr *)&client_addr, sizeof(client_addr)) == -1) {
      perror("connect");
      close(conn_fd);
      close(client_fd);
      continue;
    }

    // Send the request to the target host
    if (write(client_fd, request, strlen(request)) == -1) {
      perror("write");
      close(conn_fd);
      close(client_fd);
      continue;
    }

    // Read the response from the target host
    memset(response, 0, sizeof(response));
    if (read(client_fd, response, sizeof(response)) == -1) {
      perror("read");
      close(conn_fd);
      close(client_fd);
      continue;
    }

    // Send the response to the client
    if (write(conn_fd, response, strlen(response)) == -1) {
      perror("write");
      close(conn_fd);
      close(client_fd);
      continue;
    }

    // Close the connections
    close(conn_fd);
    close(client_fd);
  }

  // Close the listening socket
  close(listen_fd);

  return 0;
}