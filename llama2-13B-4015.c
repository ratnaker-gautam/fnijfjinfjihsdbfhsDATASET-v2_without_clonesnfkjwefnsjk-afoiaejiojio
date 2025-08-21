//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int server_fd, client_fd;
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in server_addr, client_addr;
  char buffer[BUFFER_SIZE];
  int bytes_sent, bytes_received;

  // Create the server socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number for the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  // Bind the server socket to the address and port
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    bytes_received = read(client_fd, buffer, BUFFER_SIZE);
    if (bytes_received < 0) {
      perror("read failed");
      exit(EXIT_FAILURE);
    }

    // Check if the client sent a "GET /upload" request
    if (strstr(buffer, "GET /upload") != NULL) {
      // Accept the file upload
      char *file_name = strtok(buffer, " ");
      char *file_path = "/uploads/";
      int file_len = strlen(file_path) + strlen(file_name) + 1;
      char *file_ptr = (char *)malloc(file_len);
      memset(file_ptr, 0, file_len);

      // Read the file from the client
      bytes_received = read(client_fd, file_ptr, file_len);
      if (bytes_received < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
      }

      // Save the file to the server
      if (mkdir("/uploads/", 0777) < 0) {
        perror("mkdir failed");
        exit(EXIT_FAILURE);
      }
      strcat(file_ptr, "/uploads/");
      strcat(file_ptr, file_name);
      if (write(file_ptr, 1, strlen(file_ptr)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
      }

      printf("File uploaded successfully! %s\n", file_name);
    } else {
      // Send the custom "Hello, World!" message
      char *message = "Hello, World!";
      bytes_sent = send(client_fd, message, strlen(message), 0);
      if (bytes_sent < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
      }
    }

    // Close the client socket
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return 0;
}