//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define HOST_NAME "localhost"
#define PORT_NUM 5000

int main() {

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT_NUM));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Connect to the server
  struct sockaddr_in serv_addr;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT_NUM);
  serv_addr.sin_addr.s_addr = inet_addr(HOST_NAME);
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send QoS data
  char msg[] = "This is a QoS message";
  if (send(sockfd, msg, strlen(msg), 0) < 0) {
    perror("Error sending message");
    exit(1);
  }

  // Receive QoS data
  char recv_msg[1024];
  if (recv(sockfd, recv_msg, 1024, 0) < 0) {
    perror("Error receiving message");
    exit(1);
  }

  // Print the received message
  printf("Received message: %s\n", recv_msg);

  // Close the socket
  close(sockfd);

  return 0;
}