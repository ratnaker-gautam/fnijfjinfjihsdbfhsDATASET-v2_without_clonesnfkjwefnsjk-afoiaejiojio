//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Peaceful Web Server

// Serve a file
int serve_file(int client_socket, const char *filename) {
  int fd = open(filename, O_RDONLY);
  if (fd == -1) {
    return -1;
  }

  // Send the file size
  struct stat file_stat;
  if (fstat(fd, &file_stat) == -1) {
    return -1;
  }
  int file_size = file_stat.st_size;
  char file_size_str[10];
  sprintf(file_size_str, "%d", file_size);
  if (send(client_socket, file_size_str, strlen(file_size_str), 0) == -1) {
    return -1;
  }

  // Send the file contents
  char buffer[1024];
  while (1) {
    int bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == 0) {
      break;
    } else if (bytes_read == -1) {
      return -1;
    }
    if (send(client_socket, buffer, bytes_read, 0) == -1) {
      return -1;
    }
  }

  close(fd);
  return 0;
}

// Handle a client connection
int handle_client(int client_socket) {
  // Read the request
  char request[1024];
  if (recv(client_socket, request, sizeof(request), 0) == -1) {
    return -1;
  }

  // Parse the request
  char *path = strtok(request, " ");
  if (path == NULL) {
    return -1;
  }

  // Serve the file
  if (serve_file(client_socket, path) == -1) {
    return -1;
  }

  // Close the client socket
  close(client_socket);
  return 0;
}

// Main function
int main() {
  // Create a socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return -1;
  }

  // Bind the socket to an address
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080);
  server_address.sin_addr.s_addr = INADDR_ANY;
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return -1;
  }

  // Listen for connections
  if (listen(server_socket, 5) == -1) {
    perror("listen");
    return -1;
  }

  // Accept connections and handle them
  while (1) {
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    if (handle_client(client_socket) == -1) {
      perror("handle_client");
      close(client_socket);
      continue;
    }
  }

  // Close the server socket
  close(server_socket);
  return 0;
}