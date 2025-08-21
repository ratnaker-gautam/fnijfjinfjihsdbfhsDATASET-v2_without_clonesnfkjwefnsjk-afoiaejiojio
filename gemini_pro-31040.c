//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_REQUEST_SIZE 4096
#define MAX_RESPONSE_SIZE 8192

int main() {
  // Create a listening socket
  int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (listening_socket == -1) {
    perror("socket");
    return 1;
  }

  // Bind the listening socket to the address and port
  struct sockaddr_in listening_address;
  memset(&listening_address, 0, sizeof(listening_address));
  listening_address.sin_family = AF_INET;
  listening_address.sin_addr.s_addr = INADDR_ANY;
  listening_address.sin_port = htons(8080);
  if (bind(listening_socket, (struct sockaddr*)&listening_address, sizeof(listening_address)) == -1) {
    perror("bind");
    return 1;
  }

  // Listen for incoming connections
  if (listen(listening_socket, 5) == -1) {
    perror("listen");
    return 1;
  }

  // Accept incoming connections
  while (1) {
    // Accept an incoming connection
    int client_socket = accept(listening_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("accept");
      return 1;
    }

    // Read the HTTP request
    char request[MAX_REQUEST_SIZE];
    int request_size = read(client_socket, request, MAX_REQUEST_SIZE);
    if (request_size == -1) {
      perror("read");
      return 1;
    }

    // Parse the HTTP request
    char* method = strtok(request, " ");
    char* path = strtok(NULL, " ");
    char* version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
      fprintf(client_socket, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n");
      close(client_socket);
      continue;
    }

    // Remove the leading slash from the path
    if (path[0] == '/') {
      path++;
    }

    // Parse the Host header
    char* host_header = strstr(request, "Host: ");
    if (host_header == NULL) {
      fprintf(client_socket, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n");
      close(client_socket);
      continue;
    }
    host_header += strlen("Host: ");
    char* host = strtok(host_header, "\r\n");

    // Resolve the hostname
    struct hostent* remote_host = gethostbyname(host);
    if (remote_host == NULL) {
      fprintf(client_socket, "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n");
      close(client_socket);
      continue;
    }

    // Create a socket to connect to the remote host
    int remote_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (remote_socket == -1) {
      perror("socket");
      return 1;
    }

    // Connect to the remote host
    struct sockaddr_in remote_address;
    memset(&remote_address, 0, sizeof(remote_address));
    remote_address.sin_family = AF_INET;
    remote_address.sin_addr.s_addr = ((struct in_addr*)remote_host->h_addr_list[0])->s_addr;
    remote_address.sin_port = htons(80);
    if (connect(remote_socket, (struct sockaddr*)&remote_address, sizeof(remote_address)) == -1) {
      perror("connect");
      return 1;
    }

    // Send the HTTP request to the remote host
    if (write(remote_socket, request, request_size) == -1) {
      perror("write");
      return 1;
    }

    // Read the HTTP response from the remote host
    char response[MAX_RESPONSE_SIZE];
    int response_size = read(remote_socket, response, MAX_RESPONSE_SIZE);
    if (response_size == -1) {
      perror("read");
      return 1;
    }

    // Send the HTTP response to the client
    if (write(client_socket, response, response_size) == -1) {
      perror("write");
      return 1;
    }

    // Close the client socket
    close(client_socket);

    // Close the remote socket
    close(remote_socket);
  }

  // Close the listening socket
  close(listening_socket);

  return 0;
}