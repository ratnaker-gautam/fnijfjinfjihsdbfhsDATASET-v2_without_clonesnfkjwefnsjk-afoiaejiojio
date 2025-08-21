//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 21

int main() {
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Connection failed");
    exit(1);
  }

  // Receive welcome message from the server
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("Read failed");
    exit(1);
  }
  printf("%s", buffer);

  // Login to the server
  char username[20], password[20];
  printf("Enter username: ");
  scanf("%s", username);
  printf("Enter password: ");
  scanf("%s", password);

  char login_command[100];
  sprintf(login_command, "USER %s\r\n", username);
  n = write(sockfd, login_command, strlen(login_command));
  if (n < 0) {
    perror("Write failed");
    exit(1);
  }

  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("Read failed");
    exit(1);
  }
  printf("%s", buffer);

  sprintf(login_command, "PASS %s\r\n", password);
  n = write(sockfd, login_command, strlen(login_command));
  if (n < 0) {
    perror("Write failed");
    exit(1);
  }

  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("Read failed");
    exit(1);
  }
  printf("%s", buffer);

  // List files on the server
  char list_command[] = "LIST\r\n";
  n = write(sockfd, list_command, strlen(list_command));
  if (n < 0) {
    perror("Write failed");
    exit(1);
  }

  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("Read failed");
    exit(1);
  }
  printf("%s", buffer);

  // Download a file from the server
  char filename[20];
  printf("Enter the name of the file to download: ");
  scanf("%s", filename);

  char download_command[100];
  sprintf(download_command, "RETR %s\r\n", filename);
  n = write(sockfd, download_command, strlen(download_command));
  if (n < 0) {
    perror("Write failed");
    exit(1);
  }

  FILE *fp = fopen(filename, "w");
  if (fp == NULL) {
    perror("File opening failed");
    exit(1);
  }

  while ((n = read(sockfd, buffer, sizeof(buffer))) > 0) {
    fwrite(buffer, 1, n, fp);
  }
  if (n < 0) {
    perror("Read failed");
    exit(1);
  }

  fclose(fp);

  // Close the connection
  close(sockfd);

  return 0;
}