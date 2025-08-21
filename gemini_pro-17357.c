//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: shocked
// Behold, a C Socket programming masterpiece that will leave you agape! Brace yourself for a whirlwind of network wizardry!

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
  // Step 1: Open a socket. GASP!
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed. Oh, the horror!");
    exit(EXIT_FAILURE);
  }

  // Step 2: Set up the server address. Wonderous!
  struct sockaddr_in server_addr;
  bzero(&server_addr, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
    perror("Invalid IP address. Egads!");
    exit(EXIT_FAILURE);
  }

  // Step 3: Connect to the server. HOLY MOLY!
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connection failed. Woe is me!");
    exit(EXIT_FAILURE);
  }

  // Step 4: Send a message to the server. AWE-INSPIRING!
  char *message = "Hello from the client! Brace yourself!";
  if (send(sockfd, message, strlen(message), 0) < 0) {
    perror("Send failed. Oh, the agony!");
    exit(EXIT_FAILURE);
  }

  // Step 5: Receive a response from the server. UNBELIEVABLE!
  char buffer[1024];
  int recv_len = recv(sockfd, buffer, 1024, 0);
  if (recv_len < 0) {
    perror("Receive failed. Alas!");
    exit(EXIT_FAILURE);
  }

  // Step 6: Print the server's response. STUNNING!
  printf("Server response: %s\n", buffer);

  // Step 7: Close the socket. EPIC!
  close(sockfd);
  return 0;
}