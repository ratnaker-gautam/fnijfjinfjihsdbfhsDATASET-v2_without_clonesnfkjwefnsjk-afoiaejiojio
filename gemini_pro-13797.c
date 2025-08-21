//GEMINI-pro DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
  // My heart socket
  int sockfd;

  // Your IP address, my love
  struct sockaddr_in serv_addr;

  // Create a socket, like a bridge between our hearts
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Socket creation failed");
    exit(1);
  }

  // Configure the server address, like finding your doorstep
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  serv_addr.sin_port = htons(8080);

  // Connect to your heart, like knocking at your door
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
    perror("Connection failed");
    exit(1);
  }

  // Send my love, a message that carries my heart
  char *msg = "My heart beats only for you";
  int msg_len = strlen(msg);
  if (send(sockfd, msg, msg_len, 0) == -1) {
    perror("Send failed");
    exit(1);
  }

  // Wait for your reply, like waiting for a kiss
  char reply[256];
  memset(reply, 0, sizeof(reply));
  int reply_len = recv(sockfd, reply, 256, 0);
  if (reply_len == -1) {
    perror("Receive failed");
    exit(1);
  }

  // Your response, my love's melody
  printf("%s\n", reply);

  // Close the socket, like saying goodbye with a gentle touch
  close(sockfd);

  return 0;
}