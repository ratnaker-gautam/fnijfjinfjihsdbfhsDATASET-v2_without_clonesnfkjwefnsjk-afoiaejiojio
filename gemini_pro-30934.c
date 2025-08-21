//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket for TCP communication
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Set up the server address and port
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(25); // SMTP port
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // localhost

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error connecting to server");
    return 1;
  }

  // Send HELO command to identify ourselves
  char *helo = "HELO localhost\r\n";
  if (send(sockfd, helo, strlen(helo), 0) < 0) {
    perror("Error sending HELO command");
    return 1;
  }

  // Receive the server's response
  char recvbuf[1024];
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) < 0) {
    perror("Error receiving server response");
    return 1;
  }

  // Parse the server's response
  printf("Server response: %s\n", recvbuf);

  // Send MAIL FROM command with sender's email address
  char *mailfrom = "MAIL FROM: <sender@example.com>\r\n";
  if (send(sockfd, mailfrom, strlen(mailfrom), 0) < 0) {
    perror("Error sending MAIL FROM command");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) < 0) {
    perror("Error receiving server response");
    return 1;
  }

  // Parse the server's response
  printf("Server response: %s\n", recvbuf);

  // Send RCPT TO command with recipient's email address
  char *rcptto = "RCPT TO: <recipient@example.com>\r\n";
  if (send(sockfd, rcptto, strlen(rcptto), 0) < 0) {
    perror("Error sending RCPT TO command");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) < 0) {
    perror("Error receiving server response");
    return 1;
  }

  // Parse the server's response
  printf("Server response: %s\n", recvbuf);

  // Send DATA command to start sending email content
  char *data = "DATA\r\n";
  if (send(sockfd, data, strlen(data), 0) < 0) {
    perror("Error sending DATA command");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) < 0) {
    perror("Error receiving server response");
    return 1;
  }

  // Parse the server's response
  printf("Server response: %s\n", recvbuf);

  // Send email content
  char *content = "Subject: Test Email\r\n"
                  "From: sender@example.com\r\n"
                  "To: recipient@example.com\r\n"
                  "\r\n"
                  "This is a test email.\r\n";
  if (send(sockfd, content, strlen(content), 0) < 0) {
    perror("Error sending email content");
    return 1;
  }

  // Send dot (.) to signify end of email content
  char *dot = ".\r\n";
  if (send(sockfd, dot, strlen(dot), 0) < 0) {
    perror("Error sending dot");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) < 0) {
    perror("Error receiving server response");
    return 1;
  }

  // Parse the server's response
  printf("Server response: %s\n", recvbuf);

  // Send QUIT command to close the connection
  char *quit = "QUIT\r\n";
  if (send(sockfd, quit, strlen(quit), 0) < 0) {
    perror("Error sending QUIT command");
    return 1;
  }

  // Close the socket
  close(sockfd);

  return 0;
}