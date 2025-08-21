//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

// Global variables, because why not?
int sock; // socket, duh
int port = 8080; // because 8080 is the best port ever
char server_message[MAX_SERVER_LENGTH]; // for sending messages to clients
char client_message[MAX_CLIENT_LENGTH]; // for receiving messages from clients

// Function to listen for incoming connections
void listen_for_connections() {
  printf("Listening for incoming connections...\n");
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }
  printf("Socket created successfully\n");

  // Set up the server address
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Bind the socket to the server address
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(EXIT_FAILURE);
  }
  printf("Socket bound successfully\n");

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }
  printf("Listening for connections...\n");
}

// Function to handle incoming connections
void handle_incoming_connections() {
  printf("Handling incoming connections...\n");
  sock = accept(sock, NULL, NULL);
  if (sock < 0) {
    perror("Error accepting incoming connection");
    exit(EXIT_FAILURE);
  }
  printf("Incoming connection accepted successfully\n");

  // Read message from client
  read_message(sock);

  // Send message to client
  send_message(sock, "Hello, client!");

  // Close the socket
  close(sock);
}

// Function to read message from client
void read_message(int sock) {
  printf("Reading message from client...\n");
  int bytes_read = read(sock, client_message, MAX_CLIENT_LENGTH);
  if (bytes_read < 0) {
    perror("Error reading message from client");
    exit(EXIT_FAILURE);
  }
  printf("Message read successfully (%d bytes)\n", bytes_read);
}

// Function to send message to client
void send_message(int sock, char *message) {
  printf("Sending message to client...\n");
  int bytes_sent = send(sock, message, strlen(message), 0);
  if (bytes_sent < 0) {
    perror("Error sending message to client");
    exit(EXIT_FAILURE);
  }
  printf("Message sent successfully (%d bytes)\n", bytes_sent);
}

int main() {
  listen_for_connections();
  handle_incoming_connections();
  return 0;
}