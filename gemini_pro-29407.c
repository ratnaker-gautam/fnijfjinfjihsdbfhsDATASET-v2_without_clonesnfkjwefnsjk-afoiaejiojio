//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX_LINE 1024

// Function to send data to the server
int send_data(int sockfd, char *data) {
  int n = write(sockfd, data, strlen(data));
  if (n < 0) {
    perror("Error sending data");
    return -1;
  }
  return 0;
}

// Function to receive data from the server
int receive_data(int sockfd, char *data) {
  int n = read(sockfd, data, MAX_LINE);
  if (n < 0) {
    perror("Error receiving data");
    return -1;
  }
  return n;
}

// Main function
int main(int argc, char *argv[]) {
  int sockfd;
  struct sockaddr_in servaddr;
  char data[MAX_LINE];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    return -1;
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
    perror("Error setting server address");
    return -1;
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error connecting to server");
    return -1;
  }

  // Send data to the server
  printf("Enter data to send to the server: ");
  fgets(data, MAX_LINE, stdin);
  if (send_data(sockfd, data) < 0) {
    return -1;
  }

  // Receive data from the server
  int n = receive_data(sockfd, data);
  if (n < 0) {
    return -1;
  }

  // Print the received data
  printf("Received data from the server: %s", data);

  // Close the socket
  close(sockfd);

  return 0;
}