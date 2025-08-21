//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
  // Initialize the socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the server address.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(25);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server.
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the HELO command.
  char *helo_command = "HELO localhost\r\n";
  if (send(sockfd, helo_command, strlen(helo_command), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response.
  char recv_buffer[1024];
  if (recv(sockfd, recv_buffer, sizeof(recv_buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the server's response.
  printf("%s", recv_buffer);

  // Send the MAIL FROM command.
  char *mail_from_command = "MAIL FROM: <sender@localhost>\r\n";
  if (send(sockfd, mail_from_command, strlen(mail_from_command), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response.
  if (recv(sockfd, recv_buffer, sizeof(recv_buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the server's response.
  printf("%s", recv_buffer);

  // Send the RCPT TO command.
  char *rcpt_to_command = "RCPT TO: <recipient@localhost>\r\n";
  if (send(sockfd, rcpt_to_command, strlen(rcpt_to_command), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response.
  if (recv(sockfd, recv_buffer, sizeof(recv_buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the server's response.
  printf("%s", recv_buffer);

  // Send the DATA command.
  char *data_command = "DATA\r\n";
  if (send(sockfd, data_command, strlen(data_command), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response.
  if (recv(sockfd, recv_buffer, sizeof(recv_buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the server's response.
  printf("%s", recv_buffer);

  // Send the email message.
  char *email_message = "Subject: Test Email\r\n\r\nThis is a test email.\r\n";
  if (send(sockfd, email_message, strlen(email_message), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Send the QUIT command.
  char *quit_command = "QUIT\r\n";
  if (send(sockfd, quit_command, strlen(quit_command), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}