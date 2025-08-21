//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock, client_sock;
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Print the server address and port
  printf("Server listening on port %d...\n", PORT);

  // Bind the socket to the address and port
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };
  if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection
  client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  // Print the client address and port
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  getpeername(client_sock, (struct sockaddr*)&client_addr, &client_addr_len);
  printf("Client connected from address %s port %d...\n",
         inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

  // Send and receive data using the socket
  char buffer[1024];
  int bytes_sent, bytes_received;
  printf("Please enter some data to send: ");
  fgets(buffer, 1024, stdin);
  bytes_sent = send(client_sock, buffer, strlen(buffer), 0);
  if (bytes_sent < 0) {
    perror("Sending failed");
    exit(EXIT_FAILURE);
  }
  printf("Data sent successfully\n");

  bytes_received = recv(client_sock, buffer, 1024, 0);
  if (bytes_received < 0) {
    perror("Receiving failed");
    exit(EXIT_FAILURE);
  }
  printf("Received data: %s\n", buffer);

  // Close the sockets
  close(sock);
  close(client_sock);

  return 0;
}