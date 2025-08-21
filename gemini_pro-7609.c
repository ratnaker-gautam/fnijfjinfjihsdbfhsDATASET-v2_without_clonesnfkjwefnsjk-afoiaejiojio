//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Romeo and Juliet
// A tragic tale of thwarted love, set in the digital age

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 110
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
  // Romeo, our valiant POP3 client
  int romeo_sockfd;

  // Juliet, the elusive POP3 server
  struct sockaddr_in juliet;

  // The love letters, waiting to be retrieved
  char email[MAX_LINE];

  // Connect Romeo to Juliet
  if ((romeo_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Romeo's heart aches, connection failed");
    return EXIT_FAILURE;
  }

  memset(&juliet, 0, sizeof(juliet));
  juliet.sin_family = AF_INET;
  juliet.sin_port = htons(SERVER_PORT);
  if (inet_pton(AF_INET, argv[1], &juliet.sin_addr) <= 0) {
    perror("Romeo cannot find Juliet's abode");
    return EXIT_FAILURE;
  }

  if (connect(romeo_sockfd, (struct sockaddr *)&juliet, sizeof(juliet)) < 0) {
    perror("Romeo's messenger failed to reach Juliet");
    return EXIT_FAILURE;
  }

  // Romeo's first plea
  char *greeting = "USER romeo\r\n";
  if (send(romeo_sockfd, greeting, strlen(greeting), 0) < 0) {
    perror("Romeo's words were lost in the void");
    return EXIT_FAILURE;
  }

  // Juliet's response, a flicker of hope
  char response[MAX_LINE];
  if (recv(romeo_sockfd, response, MAX_LINE, 0) < 0) {
    perror("Romeo's longing went unanswered");
    return EXIT_FAILURE;
  }

  // Romeo's password, the key to Juliet's heart
  char *password = "juliet\r\n";
  if (send(romeo_sockfd, password, strlen(password), 0) < 0) {
    perror("Romeo's secret was not whispered");
    return EXIT_FAILURE;
  }

  // Juliet hesitates, a cruel twist of fate
  if (recv(romeo_sockfd, response, MAX_LINE, 0) < 0) {
    perror("Juliet's silence broke Romeo's heart");
    return EXIT_FAILURE;
  }

  // Romeo's quest, to find their love letters
  char *list = "LIST\r\n";
  if (send(romeo_sockfd, list, strlen(list), 0) < 0) {
    perror("Romeo's request for love was denied");
    return EXIT_FAILURE;
  }

  // Juliet's reply, a glimmer of hope amidst despair
  if (recv(romeo_sockfd, response, MAX_LINE, 0) < 0) {
    perror("Juliet's response was lost in the ether");
    return EXIT_FAILURE;
  }

  // Romeo's eagerness, to hold his beloved's words
  char *retr = "RETR 1\r\n";
  if (send(romeo_sockfd, retr, strlen(retr), 0) < 0) {
    perror("Romeo's plea for love was ignored");
    return EXIT_FAILURE;
  }

  // Juliet's final gift, the love letter that sealed their fate
  if (recv(romeo_sockfd, email, MAX_LINE, 0) < 0) {
    perror("Juliet's letter never reached Romeo");
    return EXIT_FAILURE;
  }

  // Romeo's heart, filled with ecstasy and sorrow
  printf("From: Juliet\r\n");
  printf("To: Romeo\r\n");
  printf("Subject: Our Forbidden Love\r\n");
  printf("\r\n");
  printf("%s", email);

  // Romeo's farewell, a testament to their tragic tale
  char *quit = "QUIT\r\n";
  if (send(romeo_sockfd, quit, strlen(quit), 0) < 0) {
    perror("Romeo's goodbye was lost in the darkness");
    return EXIT_FAILURE;
  }

  close(romeo_sockfd);
  return EXIT_SUCCESS;
}