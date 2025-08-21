//Gemma-7B DATASET v1.0 Category: Building a POP3 Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define POP3_PORT 110

struct POP3_message {
  char *subject;
  char *body;
  int size;
};

void handle_pop3_message(int sockfd, struct POP3_message *message) {
  char buffer[1024];
  int read_bytes = recv(sockfd, buffer, 1024, 0);
  if (read_bytes > 0) {
    message->subject = strdup(buffer);
    message->body = strdup(buffer + strcspn(buffer, "\n") + 1);
    message->size = read_bytes;
  }
}

int main() {
  int sockfd;
  struct sockaddr_in server_addr;
  struct POP3_message message;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(POP3_PORT));
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_family = AF_INET;
  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  listen(sockfd, 1);

  while (1) {
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_len;

    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

    handle_pop3_message(client_sockfd, &message);

    printf("Subject: %s\n", message.subject);
    printf("Body: %s\n", message.body);
    printf("Size: %d\n", message.size);

    close(client_sockfd);
  }

  return 0;
}