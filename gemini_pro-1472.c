//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25
#define SMTP_RESPONSE_SIZE 4096

void say_hello(int sockfd) {
  char buffer[SMTP_RESPONSE_SIZE];
  if (send(sockfd, "HELO localhost\r\n", 16, 0) < 0) {
    perror("send");
    exit(1);
  }
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("Received: %s\n", buffer);
}

void send_email(int sockfd, char *from, char *to, char *subject, char *body) {
  char buffer[SMTP_RESPONSE_SIZE];
  if (send(sockfd, "MAIL FROM: <%s>\r\n", 20, 0) < 0) {
    perror("send");
    exit(1);
  }
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("Received: %s\n", buffer);
  if (send(sockfd, "RCPT TO: <%s>\r\n", 18, 0) < 0) {
    perror("send");
    exit(1);
  }
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("Received: %s\n", buffer);
  if (send(sockfd, "DATA\r\n", 6, 0) < 0) {
    perror("send");
    exit(1);
  }
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("Received: %s\n", buffer);
  if (send(sockfd, "From: <%s>\r\n", 14, 0) < 0) {
    perror("send");
    exit(1);
  }
  if (send(sockfd, "To: <%s>\r\n", 12, 0) < 0) {
    perror("send");
    exit(1);
  }
  if (send(sockfd, "Subject: %s\r\n", 15, 0) < 0) {
    perror("send");
    exit(1);
  }
  if (send(sockfd, body, strlen(body), 0) < 0) {
    perror("send");
    exit(1);
  }
  if (send(sockfd, "\r\n.\r\n", 5, 0) < 0) {
    perror("send");
    exit(1);
  }
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("Received: %s\n", buffer);
}

int main() {
  int sockfd;
  struct sockaddr_in server_addr;
  char server_ip[] = "127.0.0.1";
  char from[] = "sender@example.com";
  char to[] = "receiver@example.com";
  char subject[] = "Hello from C";
  char body[] = "This is an email sent from a C program.";

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(1);
  }

  // Set the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  if (inet_aton(server_ip, &server_addr.sin_addr) == 0) {
    perror("inet_aton");
    exit(1);
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Say hello to the server
  say_hello(sockfd);

  // Send an email
  send_email(sockfd, from, to, subject, body);

  // Close the socket
  close(sockfd);

  return 0;
}