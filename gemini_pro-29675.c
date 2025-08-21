//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {

  // For the King's Messenger to deliver
  int sockfd;
  char server_ip[] = "127.0.0.1";
  int server_port = 110;
  struct sockaddr_in server_addr;
  char buffer[1024];

  // Connect to the Lord's Server
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    printf("Socket creation failed, alas!\n");
    return -1;
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(server_port);
  server_addr.sin_addr.s_addr = inet_addr(server_ip);

  if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) != 0) {
    printf("Connection to the Server failed, woe is me!\n");
    return -1;
  }

  // Receive the Server's Greeting
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Greetings from the Server: %s\n", buffer);

  // Identify myself as a humble Messenger
  char username[] = "humble_messenger";
  char password[] = "my_secret_token";

  // Send Username
  sprintf(buffer, "USER %s\r\n", username);
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server's Response: %s\n", buffer);

  // Send Password
  sprintf(buffer, "PASS %s\r\n", password);
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server's Response: %s\n", buffer);

  // List the Missives
  send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("List of Missives: %s\n", buffer);

  // Retrieve a Missive
  char missive_number[] = "1";
  sprintf(buffer, "RETR %s\r\n", missive_number);
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Retrieved Missive: %s\n", buffer);

  // Delete the Missive
  sprintf(buffer, "DELE %s\r\n", missive_number);
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server's Response: %s\n", buffer);

  // Quit the Server
  send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server's Farewell: %s\n", buffer);

  close(sockfd);
  return 0;
}