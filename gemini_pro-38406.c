//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: minimalist
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>
#include <unistd.h>

#define BUF_SIZE 4096

char *proxy_socket_path = "/tmp/http_proxy.sock";

int main() {
  struct sockaddr_un server_sockaddr;
  int server_socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);
  if (server_socket_fd == -1) {
    perror("Could not create the server socket");
    return 1;
  }

  memset(&server_sockaddr, 0, sizeof(server_sockaddr));
  server_sockaddr.sun_family = AF_UNIX;
  strcpy(server_sockaddr.sun_path, proxy_socket_path);

  if (bind(server_socket_fd, (struct sockaddr *)&server_sockaddr,
           sizeof(server_sockaddr)) == -1) {
    perror("Could not bind to the socket");
    return 1;
  }

  if (listen(server_socket_fd, 5) == -1) {
    perror("Could not listen on the socket");
    return 1;
  }

  while (true) {
    int client_socket_fd = accept(server_socket_fd, NULL, NULL);
    if (client_socket_fd == -1) {
      perror("Could not accept the client connection");
      return 1;
    }

    char buffer[BUF_SIZE];
    int bytes_received = recv(client_socket_fd, buffer, BUF_SIZE, 0);
    if (bytes_received == -1) {
      perror("Could not receive the request from the client");
      return 1;
    }

    // Parse the request
    char *host = NULL;
    char *path = NULL;
    char *port = NULL;

    char *request_line = strtok(buffer, "\r\n");
    host = strtok(request_line, ": ");
    port = strtok(NULL, " ");
    path = strtok(NULL, " ");

    // Connect to the destination server
    struct sockaddr_in destination_sockaddr;
    int destination_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (destination_socket_fd == -1) {
      perror("Could not create the destination socket");
      return 1;
    }

    memset(&destination_sockaddr, 0, sizeof(destination_sockaddr));
    destination_sockaddr.sin_family = AF_INET;
    destination_sockaddr.sin_port = htons(atoi(port));
    if (inet_pton(AF_INET, host, &destination_sockaddr.sin_addr) != 1) {
      perror("Could not convert the host address to binary form");
      return 1;
    }

    if (connect(destination_socket_fd, (struct sockaddr *)&destination_sockaddr,
                sizeof(destination_sockaddr)) == -1) {
      perror("Could not connect to the destination server");
      return 1;
    }

    // Forward the request to the destination server
    if (send(destination_socket_fd, buffer, bytes_received, 0) == -1) {
      perror("Could not send the request to the destination server");
      return 1;
    }

    // Receive the response from the destination server
    char response_buffer[BUF_SIZE];
    int bytes_read = recv(destination_socket_fd, response_buffer, BUF_SIZE, 0);
    if (bytes_read == -1) {
      perror("Could not receive the response from the destination server");
      return 1;
    }

    // Send the response to the client
    if (send(client_socket_fd, response_buffer, bytes_read, 0) == -1) {
      perror("Could not send the response to the client");
      return 1;
    }

    // Close the client and destination sockets
    close(client_socket_fd);
    close(destination_socket_fd);
  }

  return 0;
}