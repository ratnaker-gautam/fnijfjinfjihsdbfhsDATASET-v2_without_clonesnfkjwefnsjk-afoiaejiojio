//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080  // Listen on port 8080

// Global variables
int sock;      // Socket
struct sockaddr_in serv_addr; // Server address

// Function to create a socket
void create_socket() {
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }
}

// Function to bind a socket to a port
void bind_port(int port) {
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(port);
  inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
  if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }
}

// Function to listen for incoming connections
void listen_for_connections() {
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }
  printf("Listening for incoming connections...\n");
}

// Function to accept an incoming connection
void accept_connection() {
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }
  printf("Connection accepted from %s\n", inet_ntoa(client_addr.sin_addr));
}

// Function to send and receive data
void send_receive_data(int sock) {
  char message[] = "Hello, client!";
  send(sock, message, strlen(message), 0);
  char buffer[1024];
  recv(sock, buffer, 1024, 0);
  printf("Received message: %s\n", buffer);
}

int main() {
  create_socket();
  bind_port(PORT);
  listen_for_connections();
  while (1) {
    accept_connection();
    send_receive_data(sock);
  }
  return 0;
}