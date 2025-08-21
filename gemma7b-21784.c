//Gemma-7B DATASET v1.0 Category: Building a POP3 Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define POP3_PORT 143
#define POP3_HOST "localhost"

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr;
  char buffer[1024];
  char username[256], password[256], email[256];
  int read_bytes, write_bytes;
  int auth_ok = 0;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(POP3_PORT));

  // Connect to the server
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(POP3_PORT);
  serv_addr.sin_addr.s_addr = inet_addr(POP3_HOST);
  newsockfd = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

  // Authenticate
  write(newsockfd, "USER ", 5);
  read_bytes = read(newsockfd, buffer, 1024);
  strncpy(username, buffer, read_bytes - 1);

  write(newsockfd, "PASS ", 5);
  read_bytes = read(newsockfd, buffer, 1024);
  strncpy(password, buffer, read_bytes - 1);

  if (strcmp(username, "admin") == 0 && strcmp(password, "secret") == 0) {
    auth_ok = 1;
  }

  // List emails
  if (auth_ok) {
    write(newsockfd, "LIST ", 5);
    read_bytes = read(newsockfd, buffer, 1024);
    printf("%s", buffer);
  }

  // Close the socket
  close(newsockfd);

  return 0;
}