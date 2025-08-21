//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define MAX_MSG_SIZE 1024

typedef struct {
  int sockfd;
  char name[32];
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

pthread_mutex_t clients_lock = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *arg) {
  int sockfd = *(int *)arg;
  char msg[MAX_MSG_SIZE];
  int n;

  // Get the client's name
  n = recv(sockfd, msg, sizeof(msg), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    pthread_exit(NULL);
  }
  msg[n] = '\0';
  strcpy(clients[num_clients].name, msg);

  // Send a welcome message to the client
  sprintf(msg, "Welcome to the chat server, %s!", clients[num_clients].name);
  n = send(sockfd, msg, strlen(msg), 0);
  if (n < 0) {
    perror("send");
    close(sockfd);
    pthread_exit(NULL);
  }

  // Broadcast the new client's name to all other clients
  pthread_mutex_lock(&clients_lock);
  for (int i = 0; i < num_clients; i++) {
    if (clients[i].sockfd != sockfd) {
      sprintf(msg, "%s has joined the chat!", clients[num_clients].name);
      n = send(clients[i].sockfd, msg, strlen(msg), 0);
      if (n < 0) {
        perror("send");
        close(sockfd);
        pthread_mutex_unlock(&clients_lock);
        pthread_exit(NULL);
      }
    }
  }
  pthread_mutex_unlock(&clients_lock);

  // Keep reading messages from the client and broadcasting them to all other clients
  while ((n = recv(sockfd, msg, sizeof(msg), 0)) > 0) {
    msg[n] = '\0';

    // Broadcast the message to all other clients
    pthread_mutex_lock(&clients_lock);
    for (int i = 0; i < num_clients; i++) {
      if (clients[i].sockfd != sockfd) {
        sprintf(msg, "%s: %s", clients[num_clients].name, msg);
        n = send(clients[i].sockfd, msg, strlen(msg), 0);
        if (n < 0) {
          perror("send");
          close(sockfd);
          pthread_mutex_unlock(&clients_lock);
          pthread_exit(NULL);
        }
      }
    }
    pthread_mutex_unlock(&clients_lock);
  }

  // The client has disconnected, so remove them from the list of clients
  pthread_mutex_lock(&clients_lock);
  for (int i = 0; i < num_clients; i++) {
    if (clients[i].sockfd == sockfd) {
      clients[i] = clients[num_clients - 1];
      num_clients--;
      break;
    }
  }
  pthread_mutex_unlock(&clients_lock);

  // Broadcast the client's departure to all other clients
  pthread_mutex_lock(&clients_lock);
  for (int i = 0; i < num_clients; i++) {
    sprintf(msg, "%s has left the chat!", clients[num_clients].name);
    n = send(clients[i].sockfd, msg, strlen(msg), 0);
    if (n < 0) {
      perror("send");
      close(sockfd);
      pthread_mutex_unlock(&clients_lock);
      pthread_exit(NULL);
    }
  }
  pthread_mutex_unlock(&clients_lock);

  // Close the client's socket
  close(sockfd);

  // Exit the thread
  pthread_exit(NULL);
}

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  pthread_t tid;

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the port
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections and handle them in a separate thread
  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
      continue;
    }

    // Create a new thread to handle the client
    if (pthread_create(&tid, NULL, handle_client, &newsockfd) != 0) {
      perror("pthread_create");
      close(newsockfd);
      continue;
    }

    // Increment the number of clients
    pthread_mutex_lock(&clients_lock);
    clients[num_clients].sockfd = newsockfd;
    num_clients++;
    pthread_mutex_unlock(&clients_lock);
  }

  // Close the server socket
  close(sockfd);

  return 0;
}