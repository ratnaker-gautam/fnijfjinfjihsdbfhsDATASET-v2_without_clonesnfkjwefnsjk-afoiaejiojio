//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, portno;
  struct sockaddr_in serv_addr;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    return -1;
  }

  // Set the server address
  portno = 25;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(portno);
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR connecting");
    return -1;
  }

  // Send a HELO message
  snprintf(buffer, sizeof(buffer), "HELO localhost\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("ERROR sending HELO");
    return -1;
  }

  // Receive the server's response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("ERROR receiving HELO response");
    return -1;
  }

  // Send a MAIL FROM message
  snprintf(buffer, sizeof(buffer), "MAIL FROM: <sender@example.com>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("ERROR sending MAIL FROM");
    return -1;
  }

  // Receive the server's response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("ERROR receiving MAIL FROM response");
    return -1;
  }

  // Send a RCPT TO message
  snprintf(buffer, sizeof(buffer), "RCPT TO: <recipient@example.com>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("ERROR sending RCPT TO");
    return -1;
  }

  // Receive the server's response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("ERROR receiving RCPT TO response");
    return -1;
  }

  // Send a DATA message
  snprintf(buffer, sizeof(buffer), "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("ERROR sending DATA");
    return -1;
  }

  // Receive the server's response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("ERROR receiving DATA response");
    return -1;
  }

  // Send the email message
  snprintf(buffer, sizeof(buffer), "Subject: Test email\r\n\r\nThis is a test email.\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("ERROR sending email message");
    return -1;
  }

  // Send a period to end the message
  snprintf(buffer, sizeof(buffer), ".\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("ERROR sending period");
    return -1;
  }

  // Receive the server's response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("ERROR receiving final response");
    return -1;
  }

  // Close the connection
  close(sockfd);

  return 0;
}