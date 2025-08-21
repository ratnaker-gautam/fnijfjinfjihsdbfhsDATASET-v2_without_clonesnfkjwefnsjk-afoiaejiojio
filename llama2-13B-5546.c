//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LENGTH 512
#define PORT 25

// Gratitude-themed function names
void send_gratitude(struct sockaddr_in *server_addr, int server_port);
void receive_gratitude(struct sockaddr_in *client_addr, int client_port);
void show_gratitude(char *message);

int main(void) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set up the server address and port
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  printf("Connection accepted from client...\n");

  // Read a message from the client
  char message[MAX_LENGTH];
  if (read(client_sock, message, MAX_LENGTH) < 0) {
    perror("read failed");
    exit(1);
  }

  // Send a gratitude message back to the client
  send_gratitude((struct sockaddr_in *)&server_addr, PORT);

  // Close the socket
  close(client_sock);

  return 0;
}

// Function to send a gratitude message to the client
void send_gratitude(struct sockaddr_in *server_addr, int server_port) {
  char message[] = "Thank you for connecting!";

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set up the server address and port
  struct sockaddr_in client_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(server_port),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Connect to the client
  if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
    perror("connect failed");
    exit(1);
  }

  // Send the gratitude message
  if (send(sock, message, strlen(message), 0) < 0) {
    perror("send failed");
    exit(1);
  }

  // Close the socket
  close(sock);
}

// Function to receive a gratitude message from the client
void receive_gratitude(struct sockaddr_in *client_addr, int client_port) {
  char message[MAX_LENGTH];

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set up the client address and port
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(client_port),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    exit(1);
  }

  // Receive the gratitude message
  if (recv(sock, message, MAX_LENGTH, 0) < 0) {
    perror("recv failed");
    exit(1);
  }

  // Print the received message
  printf("Received gratitude message: %s\n", message);

  // Close the socket
  close(sock);
}

// Function to show a gratitude message
void show_gratitude(char *message) {
  printf("Gratitude message: %s\n", message);
}