//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

struct client_info {
  int sockfd;
  char name[256];
  int is_admin;
};

struct baggage {
  int id;
  char destination[256];
  char status[256];
};

struct airport {
  int num_clients;
  struct client_info clients[MAX_CLIENTS];
  struct baggage baggage[100];
  int num_baggage;
};

struct airport airport;

void init_airport() {
  airport.num_clients = 0;
  airport.num_baggage = 0;
}

void add_client(int sockfd, char *name, int is_admin) {
  if (airport.num_clients >= MAX_CLIENTS) {
    return;
  }

  struct client_info client;
  client.sockfd = sockfd;
  strcpy(client.name, name);
  client.is_admin = is_admin;

  airport.clients[airport.num_clients] = client;
  airport.num_clients++;
}

void remove_client(int sockfd) {
  int i;

  for (i = 0; i < airport.num_clients; i++) {
    if (airport.clients[i].sockfd == sockfd) {
      break;
    }
  }

  if (i == airport.num_clients) {
    return;
  }

  for (; i < airport.num_clients - 1; i++) {
    airport.clients[i] = airport.clients[i + 1];
  }

  airport.num_clients--;
}

void add_baggage(char *destination, char *status) {
  if (airport.num_baggage >= 100) {
    return;
  }

  struct baggage baggage;
  baggage.id = airport.num_baggage;
  strcpy(baggage.destination, destination);
  strcpy(baggage.status, status);

  airport.baggage[airport.num_baggage] = baggage;
  airport.num_baggage++;
}

void remove_baggage(int id) {
  int i;

  for (i = 0; i < airport.num_baggage; i++) {
    if (airport.baggage[i].id == id) {
      break;
    }
  }

  if (i == airport.num_baggage) {
    return;
  }

  for (; i < airport.num_baggage - 1; i++) {
    airport.baggage[i] = airport.baggage[i + 1];
  }

  airport.num_baggage--;
}

void handle_client(int sockfd) {
  char buffer[256];
  int n;

  while ((n = read(sockfd, buffer, 256)) > 0) {
    buffer[n] = '\0';

    if (strcmp(buffer, "exit") == 0) {
      remove_client(sockfd);
      break;
    }

    if (strcmp(buffer, "list clients") == 0) {
      int i;

      for (i = 0; i < airport.num_clients; i++) {
        char message[256];
        sprintf(message, "Client %d: %s\n", i + 1, airport.clients[i].name);
        write(sockfd, message, strlen(message));
      }
    }

    if (strcmp(buffer, "list baggage") == 0) {
      int i;

      for (i = 0; i < airport.num_baggage; i++) {
        char message[256];
        sprintf(message, "Baggage %d: %s (%s)\n", airport.baggage[i].id, airport.baggage[i].destination, airport.baggage[i].status);
        write(sockfd, message, strlen(message));
      }
    }

    if (strncmp(buffer, "add baggage", 11) == 0) {
      char *destination = strtok(buffer + 11, " ");
      char *status = strtok(NULL, " ");

      add_baggage(destination, status);

      char message[256];
      sprintf(message, "Baggage added: %s (%s)\n", destination, status);
      write(sockfd, message, strlen(message));
    }

    if (strncmp(buffer, "remove baggage", 13) == 0) {
      int id = atoi(buffer + 13);

      remove_baggage(id);

      char message[256];
      sprintf(message, "Baggage removed: %d\n", id);
      write(sockfd, message, strlen(message));
    }
  }
}

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));
  portno = PORT;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sockfd, (struct sockaddr *)&serv_addr,
           sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, MAX_CLIENTS);

  init_airport();

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    char buffer[256];
    int n;

    n = read(newsockfd, buffer, 256);
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    buffer[n] = '\0';

    int is_admin = 0;
    if (strcmp(buffer, "admin") == 0) {
      is_admin = 1;
    }

    char name[256];
    sprintf(name, "Client %d", airport.num_clients + 1);

    add_client(newsockfd, name, is_admin);

    handle_client(newsockfd);
  }

  close(sockfd);

  return 0;
}