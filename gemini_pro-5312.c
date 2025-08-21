//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_SIZE 1024

int main(int argc, char* argv[]) {
  int server_socket, client_socket;
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_SIZE];
  int bytes_received, bytes_sent;

  // Create a TCP socket for the server
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating server socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the server socket to the address and port
  if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding server socket");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) < 0) {
    perror("Error listening on server socket");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection
  client_socket = accept(server_socket, (struct sockaddr*)&client_addr, (socklen_t*)&client_addr);
  if (client_socket < 0) {
    perror("Error accepting client connection");
    exit(EXIT_FAILURE);
  }

  // Receive the HTTP request from the client
  bytes_received = recv(client_socket, buffer, MAX_SIZE, 0);
  if (bytes_received < 0) {
    perror("Error receiving HTTP request");
    exit(EXIT_FAILURE);
  }

  // Parse the HTTP request to get the requested URL
  char* url_start = strstr(buffer, "GET ");
  if (url_start == NULL) {
    printf("Invalid HTTP request: missing 'GET' method\n");
    exit(EXIT_FAILURE);
  }
  char* url_end = strstr(url_start, " HTTP/");
  if (url_end == NULL) {
    printf("Invalid HTTP request: missing 'HTTP/' version\n");
    exit(EXIT_FAILURE);
  }
  *url_end = '\0';
  char* url = url_start + 4;

  // Forward the HTTP request to the destination server
  int destination_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (destination_socket < 0) {
    perror("Error creating destination socket");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in destination_addr;
  destination_addr.sin_family = AF_INET;
  destination_addr.sin_port = htons(80);
  if (inet_pton(AF_INET, "127.0.0.1", &destination_addr.sin_addr) <= 0) {
    perror("Error converting destination address");
    exit(EXIT_FAILURE);
  }

  if (connect(destination_socket, (struct sockaddr*)&destination_addr, sizeof(destination_addr)) < 0) {
    perror("Error connecting to destination server");
    exit(EXIT_FAILURE);
  }

  if (send(destination_socket, buffer, bytes_received, 0) < 0) {
    perror("Error sending HTTP request to destination server");
    exit(EXIT_FAILURE);
  }

  // Receive the HTTP response from the destination server
  bytes_received = recv(destination_socket, buffer, MAX_SIZE, 0);
  if (bytes_received < 0) {
    perror("Error receiving HTTP response from destination server");
    exit(EXIT_FAILURE);
  }

  // Forward the HTTP response to the client
  if (send(client_socket, buffer, bytes_received, 0) < 0) {
    perror("Error sending HTTP response to client");
    exit(EXIT_FAILURE);
  }

  // Close the client and destination sockets
  close(client_socket);
  close(destination_socket);

  return 0;
}