//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 25
#define MAX_LINE 1024

void *send_email(void *sock_fd) {
  int sockfd = *(int *)sock_fd;
  char buffer[MAX_LINE];
  char *from_addr = "sender@example.com";
  char *to_addr = "recipient@example.com";
  char *subject = "Hello from the C Email Client!";
  char *body = "This is an email sent from a C program. I hope you're having a great day!";

  // Send the EHLO command
  sprintf(buffer, "EHLO localhost\r\n");
  write(sockfd, buffer, strlen(buffer));
  read(sockfd, buffer, MAX_LINE);

  // Send the MAIL FROM command
  sprintf(buffer, "MAIL FROM: %s\r\n", from_addr);
  write(sockfd, buffer, strlen(buffer));
  read(sockfd, buffer, MAX_LINE);

  // Send the RCPT TO command
  sprintf(buffer, "RCPT TO: %s\r\n", to_addr);
  write(sockfd, buffer, strlen(buffer));
  read(sockfd, buffer, MAX_LINE);

  // Send the DATA command
  sprintf(buffer, "DATA\r\n");
  write(sockfd, buffer, strlen(buffer));
  read(sockfd, buffer, MAX_LINE);

  // Send the email headers
  sprintf(buffer, "From: %s\r\n", from_addr);
  write(sockfd, buffer, strlen(buffer));
  sprintf(buffer, "To: %s\r\n", to_addr);
  write(sockfd, buffer, strlen(buffer));
  sprintf(buffer, "Subject: %s\r\n", subject);
  write(sockfd, buffer, strlen(buffer));

  // Send the email body
  write(sockfd, body, strlen(body));

  // Send the .\r\n command
  sprintf(buffer, ".\r\n");
  write(sockfd, buffer, strlen(buffer));
  read(sockfd, buffer, MAX_LINE);

  // Send the QUIT command
  sprintf(buffer, "QUIT\r\n");
  write(sockfd, buffer, strlen(buffer));
  read(sockfd, buffer, MAX_LINE);

  close(sockfd);

  return NULL;
}

int main() {
  int sockfd;
  struct sockaddr_in server_addr;
  pthread_t thread_id;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect() failed");
    exit(EXIT_FAILURE);
  }

  // Create a new thread to send the email
  if (pthread_create(&thread_id, NULL, send_email, &sockfd) != 0) {
    perror("pthread_create() failed");
    exit(EXIT_FAILURE);
  }

  // Wait for the thread to finish
  pthread_join(thread_id, NULL);

  return 0;
}