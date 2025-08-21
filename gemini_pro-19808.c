//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int main() {
  int listen_fd, conn_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  char buf[BUF_SIZE];
  int bytes_read, bytes_written;

  // Create a listening socket
  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd < 0) {
    perror("socket");
    return -1;
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(8080);

  // Bind the listening socket to the server address
  if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    return -1;
  }

  // Start listening for incoming connections
  if (listen(listen_fd, 5) < 0) {
    perror("listen");
    return -1;
  }

  // Accept an incoming connection
  client_addr_len = sizeof(client_addr);
  conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (conn_fd < 0) {
    perror("accept");
    return -1;
  }

  // Read the HTTP request from the client
  bytes_read = read(conn_fd, buf, BUF_SIZE);
  if (bytes_read < 0) {
    perror("read");
    return -1;
  }

  // Parse the HTTP request to get the URL
  char *url = strstr(buf, "GET ") + 4;
  *strstr(url, " HTTP") = '\0';

  // Connect to the remote server
  int remote_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (remote_fd < 0) {
    perror("socket");
    return -1;
  }

  struct sockaddr_in remote_addr;
  memset(&remote_addr, 0, sizeof(remote_addr));
  remote_addr.sin_family = AF_INET;
  remote_addr.sin_port = htons(80);

  if (inet_pton(AF_INET, "127.0.0.1", &remote_addr.sin_addr.s_addr) <= 0) {
    perror("inet_pton");
    return -1;
  }

  if (connect(remote_fd, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) < 0) {
    perror("connect");
    return -1;
  }

  // Forward the HTTP request to the remote server
  bytes_written = write(remote_fd, buf, bytes_read);
  if (bytes_written < 0) {
    perror("write");
    return -1;
  }

  // Read the HTTP response from the remote server
  bytes_read = read(remote_fd, buf, BUF_SIZE);
  if (bytes_read < 0) {
    perror("read");
    return -1;
  }

  // Forward the HTTP response to the client
  bytes_written = write(conn_fd, buf, bytes_read);
  if (bytes_written < 0) {
    perror("write");
    return -1;
  }

  // Close the client connection
  close(conn_fd);

  // Close the remote connection
  close(remote_fd);

  // Close the listening socket
  close(listen_fd);

  return 0;
}