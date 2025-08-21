//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
  int sockfd, n;
  struct sockaddr_in server_addr;
  char buffer[BUFFER_SIZE];
  
  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    printf("Error creating socket\n");
    exit(1);
  }
  
  // Set server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(25);
  inet_pton(AF_INET, "smtp.gmail.com", &server_addr.sin_addr);
  
  // Connect to server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    printf("Error connecting to server\n");
    exit(1);
  }
  
  // Send HELO command
  send(sockfd, "HELO localhost\r\n", strlen("HELO localhost\r\n"), 0);
  
  // Send MAIL FROM command
  send(sockfd, "MAIL FROM: <sender@example.com>\r\n", strlen("MAIL FROM: <sender@example.com>\r\n"), 0);
  
  // Send RCPT TO command
  send(sockfd, "RCPT TO: <recipient@example.com>\r\n", strlen("RCPT TO: <recipient@example.com>\r\n"), 0);
  
  // Send DATA command
  send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0);
  
  // Send message body
  send(sockfd, "Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n", strlen("Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n"), 0);
  
  // Receive server response
  while ((n = recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
    printf("%s", buffer);
  }
  
  // Close socket
  close(sockfd);
  
  return 0;
}