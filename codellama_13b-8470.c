//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <ctype.h>

#define POP3_PORT 110
#define BUF_SIZE 1024

struct pop3_message {
  char from[BUF_SIZE];
  char to[BUF_SIZE];
  char subject[BUF_SIZE];
  char body[BUF_SIZE];
};

void print_pop3_message(struct pop3_message msg) {
  printf("From: %s\n", msg.from);
  printf("To: %s\n", msg.to);
  printf("Subject: %s\n", msg.subject);
  printf("Body: %s\n", msg.body);
}

int main(int argc, char *argv[]) {
  struct sockaddr_in server_addr;
  struct sockaddr_in client_addr;
  int sockfd, n;
  char buffer[BUF_SIZE];
  char *p;
  struct pop3_message msg;

  /* Create a socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  /* Set up the server address */
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  bzero(&(server_addr.sin_zero), 8);

  /* Connect to the server */
  n = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (n < 0) {
    perror("connect");
    exit(1);
  }

  /* Send the USER command */
  n = write(sockfd, "USER", 4);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Send the PASS command */
  n = write(sockfd, "PASS", 4);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Send the RETR command */
  n = write(sockfd, "RETR", 4);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Read the response from the server */
  n = read(sockfd, buffer, BUF_SIZE);
  if (n < 0) {
    perror("read");
    exit(1);
  }

  /* Parse the response */
  p = strtok(buffer, "\r\n");
  while (p != NULL) {
    if (strstr(p, "From:") != NULL) {
      strcpy(msg.from, p + 5);
    } else if (strstr(p, "To:") != NULL) {
      strcpy(msg.to, p + 3);
    } else if (strstr(p, "Subject:") != NULL) {
      strcpy(msg.subject, p + 8);
    } else if (strstr(p, "Body:") != NULL) {
      strcpy(msg.body, p + 5);
    }
    p = strtok(NULL, "\r\n");
  }

  /* Print the message */
  print_pop3_message(msg);

  /* Close the socket */
  close(sockfd);

  return 0;
}