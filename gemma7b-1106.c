//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

typedef struct User {
  char name[20];
  char email[50];
  int age;
} User;

User users[10] = {
  {"John Doe", "john.doe@gmail.com", 25},
  {"Jane Doe", "jane.doe@gmail.com", 30},
  {"Peter Pan", "peter.pan@neverland.com", 12}
};

void handle_client(int sockfd) {
  char buf[1024];
  int nread = read(sockfd, buf, 1024);
  buf[nread] = '\0';

  char *method = strstr(buf, "GET") ? "GET" : strstr(buf, "POST") ? "POST" : "UNKNOWN";

  if (strcmp(method, "GET") == 0) {
    // Get user data
    char *name = strstr(buf, "name=");
    if (name) {
      name = name + 5;
      for (int i = 0; i < 10; i++) {
        if (strcmp(users[i].name, name) == 0) {
          printf("User: %s, Email: %s, Age: %d\n", users[i].name, users[i].email, users[i].age);
        }
      }
    } else {
      printf("Error: Invalid request.\n");
    }
  } else if (strcmp(method, "POST") == 0) {
    // Create new user
    User newUser;
    strcpy(newUser.name, strstr(buf, "name="));
    strcpy(newUser.email, strstr(buf, "email="));
    newUser.age = atoi(strstr(buf, "age="));

    for (int i = 0; i < 10; i++) {
      if (users[i].name[0] == '\0') {
        strcpy(users[i].name, newUser.name);
        strcpy(users[i].email, newUser.email);
        users[i].age = newUser.age;
        printf("New user created: %s, Email: %s, Age: %d\n", users[i].name, users[i].email, users[i].age);
        break;
      }
    }
  } else {
    printf("Error: Invalid method.\n");
  }

  close(sockfd);
}

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;

  // Bind to port 8080
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  server_addr.sin_port = htons(PORT);
  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Listen for connections
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    handle_client(newsockfd);
  }

  close(sockfd);

  return 0;
}