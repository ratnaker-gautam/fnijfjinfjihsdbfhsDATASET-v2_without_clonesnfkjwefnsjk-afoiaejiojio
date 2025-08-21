//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: satisfied
#include <stdio.h>
#include <netdb.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct {
  char name[256];
  int age;
  char occupation[256];
} employee_t;

employee_t employees[10] = {
  {"John Doe", 25, "Software Engineer"},
  {"Jane Doe", 30, "Marketing Manager"},
  {"Peter Pan", 12, "Student"},
  {"Mary Poppins", 22, "Teacher"},
  {"Batman", 35, "Detective"},
  {"Superman", 40, "Hero"},
  {"Spider-Man", 20, "Web-Slinger"},
  {"Iron Man", 32, "CEO"},
  {"Hulk", 28, "Smasher"},
  {"Thor", 26, "God of Thunder"}
};

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_BUFFER_SIZE];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  read(newsockfd, buffer, MAX_BUFFER_SIZE);
  printf("Client: %s\n", buffer);

  write(newsockfd, "Hello, world!", MAX_BUFFER_SIZE);
  close(newsockfd);
  close(sockfd);

  return 0;
}