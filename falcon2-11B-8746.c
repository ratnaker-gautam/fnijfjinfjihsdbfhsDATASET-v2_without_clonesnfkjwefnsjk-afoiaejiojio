//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 1234

void send_email(char *email, char *subject, char *message);

int main() {
  struct sockaddr_in server;
  int sockfd, bytes_sent;
  char buffer[1024];

  // Create socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Set up server address struct
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  if (inet_pton(AF_INET, "127.0.0.1", &server.sin_addr) <= 0) {
    fprintf(stderr, "Error, could not resolve address\n");
    return 1;
  }

  // Connect to server
  if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Error connecting");
    return 1;
  }

  while (1) {
    printf("Enter email address: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = 0;

    printf("Enter subject: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = 0;

    printf("Enter message: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = 0;

    send_email(buffer, buffer, buffer);
  }

  return 0;
}

void send_email(char *email, char *subject, char *message) {
  int client_sockfd, bytes_sent;
  struct sockaddr_in client;
  char buffer[1024];

  // Create socket
  if ((client_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Error creating socket");
    return;
  }

  // Set up client address struct
  client.sin_family = AF_INET;
  client.sin_port = htons(PORT);
  if (inet_pton(AF_INET, "127.0.0.1", &client.sin_addr) <= 0) {
    fprintf(stderr, "Error, could not resolve address\n");
    return;
  }

  // Connect to server
  if (connect(client_sockfd, (struct sockaddr *)&client, sizeof(client)) < 0) {
    perror("Error connecting");
    return;
  }

  printf("Sending email to %s...\n", email);

  // Send email message
  strcpy(buffer, "To: ");
  strcat(buffer, email);
  strcat(buffer, "\n");
  strcat(buffer, "Subject: ");
  strcat(buffer, subject);
  strcat(buffer, "\n");
  strcat(buffer, message);
  strcat(buffer, "\n.\n");

  bytes_sent = send(client_sockfd, buffer, strlen(buffer), 0);
  if (bytes_sent < 0) {
    perror("Error sending email");
    return;
  }

  printf("Email sent successfully!\n");

  close(client_sockfd);
}