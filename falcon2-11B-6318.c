//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

void connect_to_IMAP(char* hostname, char* username, char* password, int port) {
  struct sockaddr_in server_address;
  int sockfd;
  int optval = 1;
  int rc;

  memset((char*)&server_address, '\0', sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(port);
  if(inet_pton(AF_INET, hostname, &server_address.sin_addr)<=0) {
    printf("Invalid hostname\n");
    return;
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if(sockfd == -1) {
    printf("Socket creation failed\n");
    return;
  }
  rc = setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(int));
  if(rc == -1) {
    printf("Failed to set socket option\n");
    return;
  }
  rc = connect(sockfd, (struct sockaddr*)&server_address, sizeof(server_address));
  if(rc == -1) {
    printf("Connection failed\n");
    return;
  }

  char buffer[256];
  printf("Authenticating...\n");
  rc = send(sockfd, "AUTH LOGIN\r\n", 15, 0);
  if(rc == -1) {
    printf("Failed to authenticate\n");
    return;
  }
  memset(buffer, '\0', sizeof(buffer));
  rc = recv(sockfd, buffer, sizeof(buffer)-1, 0);
  if(rc == -1) {
    printf("Failed to receive response\n");
    return;
  }
  if(strcmp(buffer, "OK") == 0) {
    printf("Authentication successful\n");
  } else {
    printf("Authentication failed\n");
  }

  printf("Logging in...\n");
  rc = send(sockfd, "LOGIN %s %s\r\n", username, password);
  if(rc == -1) {
    printf("Failed to login\n");
    return;
  }
  memset(buffer, '\0', sizeof(buffer));
  rc = recv(sockfd, buffer, sizeof(buffer)-1, 0);
  if(rc == -1) {
    printf("Failed to receive response\n");
    return;
  }
  if(strcmp(buffer, "OK") == 0) {
    printf("Login successful\n");
  } else {
    printf("Login failed\n");
  }

  printf("Logging out...\n");
  rc = send(sockfd, "LOGOUT\r\n", 9, 0);
  if(rc == -1) {
    printf("Failed to logout\n");
    return;
  }
  memset(buffer, '\0', sizeof(buffer));
  rc = recv(sockfd, buffer, sizeof(buffer)-1, 0);
  if(rc == -1) {
    printf("Failed to receive response\n");
    return;
  }
  if(strcmp(buffer, "OK") == 0) {
    printf("Logout successful\n");
  } else {
    printf("Logout failed\n");
  }

  close(sockfd);
}

int main() {
  char* hostname = "imap.example.com";
  char* username = "myusername";
  char* password = "mypassword";
  int port = 143;
  connect_to_IMAP(hostname, username, password, port);
  return 0;
}