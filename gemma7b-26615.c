//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_BUFFER_SIZE 1024

int main() {
  int sockfd, send_len, recv_len, port, i, status;
  struct sockaddr_in server_addr;
  char buffer[MAX_BUFFER_SIZE];

  printf("Preparing for the sonic assault...\n");

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd == -1) {
    perror("Socket creation failed");
    exit(1);
  }

  // Define the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

  // Connect to the server
  status = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (status == -1) {
    perror("Connection failed");
    exit(1);
  }

  // Send a ping message
  printf("Pinging... ");
  send_len = send(sockfd, "PING", 5, 0);
  if (send_len == -1) {
    perror("Sending failed");
    exit(1);
  }

  // Receive the response
  recv_len = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
  if (recv_len == -1) {
    perror("Receiving failed");
    exit(1);
  }

  // Print the response
  printf("Response: %s\n", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}