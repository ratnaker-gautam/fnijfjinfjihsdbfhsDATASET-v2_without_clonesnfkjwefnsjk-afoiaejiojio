//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 25

int main(int argc, char *argv[]) {
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char buffer[256];

  if (argc < 3) {
    fprintf(stderr, "Usage: %s <server_ip> <recipient>\n", argv[0]);
    return EXIT_FAILURE;
  }

  /* Create a socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    return EXIT_FAILURE;
  }

  /* Set up the server address */
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = inet_addr(argv[1]);

  /* Connect to the server */
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR connecting");
    return EXIT_FAILURE;
  }

  /* Send the HELO command */
  strcpy(buffer, "HELO world\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("ERROR writing to socket");
    return EXIT_FAILURE;
  }

  /* Read the server's response */
  n = read(sockfd, buffer, sizeof(buffer) - 1);
  if (n < 0) {
    perror("ERROR reading from socket");
    return EXIT_FAILURE;
  }
  buffer[n] = '\0';
  printf("Server: %s", buffer);

  /* Send the MAIL FROM command */
  strcpy(buffer, "MAIL FROM: <sender@example.com>\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("ERROR writing to socket");
    return EXIT_FAILURE;
  }

  /* Read the server's response */
  n = read(sockfd, buffer, sizeof(buffer) - 1);
  if (n < 0) {
    perror("ERROR reading from socket");
    return EXIT_FAILURE;
  }
  buffer[n] = '\0';
  printf("Server: %s", buffer);

  /* Send the RCPT TO command */
  strcpy(buffer, "RCPT TO: <recipient@example.com>\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("ERROR writing to socket");
    return EXIT_FAILURE;
  }

  /* Read the server's response */
  n = read(sockfd, buffer, sizeof(buffer) - 1);
  if (n < 0) {
    perror("ERROR reading from socket");
    return EXIT_FAILURE;
  }
  buffer[n] = '\0';
  printf("Server: %s", buffer);

  /* Send the DATA command */
  strcpy(buffer, "DATA\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("ERROR writing to socket");
    return EXIT_FAILURE;
  }

  /* Read the server's response */
  n = read(sockfd, buffer, sizeof(buffer) - 1);
  if (n < 0) {
    perror("ERROR reading from socket");
    return EXIT_FAILURE;
  }
  buffer[n] = '\0';
  printf("Server: %s", buffer);

  /* Send the email message */
  strcpy(buffer, "From: sender@example.com\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("ERROR writing to socket");
    return EXIT_FAILURE;
  }
  strcpy(buffer, "To: recipient@example.com\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("ERROR writing to socket");
    return EXIT_FAILURE;
  }
  strcpy(buffer, "Subject: Test email\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("ERROR writing to socket");
    return EXIT_FAILURE;
  }
  strcpy(buffer, "\r\nThis is a test email.\r\n.\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("ERROR writing to socket");
    return EXIT_FAILURE;
  }

  /* Read the server's response */
  n = read(sockfd, buffer, sizeof(buffer) - 1);
  if (n < 0) {
    perror("ERROR reading from socket");
    return EXIT_FAILURE;
  }
  buffer[n] = '\0';
  printf("Server: %s", buffer);

  /* Close the socket */
  close(sockfd);

  return EXIT_SUCCESS;
}