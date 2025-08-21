//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080

typedef struct {
  int sockfd;
  struct sockaddr_in addr;
} client_t;

typedef struct {
  int num_questions;
  char questions[100][100];
  char answers[100][100];
} exam_t;

exam_t exam;

void *handle_client(void *arg) {
  client_t *client = (client_t *)arg;

  // Send the exam to the client
  send(client->sockfd, &exam, sizeof(exam), 0);

  // Receive the answers from the client
  char answers[100][100];
  recv(client->sockfd, answers, sizeof(answers), 0);

  // Grade the exam
  int score = 0;
  for (int i = 0; i < exam.num_questions; i++) {
    if (strcmp(answers[i], exam.answers[i]) == 0) {
      score++;
    }
  }

  // Send the score to the client
  send(client->sockfd, &score, sizeof(score), 0);

  // Close the client socket
  close(client->sockfd);

  return NULL;
}

int main() {
  // Create the exam
  exam.num_questions = 10;
  strcpy(exam.questions[0], "What is the capital of France?");
  strcpy(exam.answers[0], "Paris");
  strcpy(exam.questions[1], "What is the largest ocean in the world?");
  strcpy(exam.answers[1], "Pacific Ocean");
  strcpy(exam.questions[2], "What is the name of the tallest mountain in the world?");
  strcpy(exam.answers[2], "Mount Everest");
  strcpy(exam.questions[3], "What is the name of the largest country in the world?");
  strcpy(exam.answers[3], "Russia");
  strcpy(exam.questions[4], "What is the name of the most populous country in the world?");
  strcpy(exam.answers[4], "China");
  strcpy(exam.questions[5], "What is the name of the currency used in the United States?");
  strcpy(exam.answers[5], "US dollar");
  strcpy(exam.questions[6], "What is the name of the current president of the United States?");
  strcpy(exam.answers[6], "Joe Biden");
  strcpy(exam.questions[7], "What is the name of the CEO of Amazon?");
  strcpy(exam.answers[7], "Andy Jassy");
  strcpy(exam.questions[8], "What is the name of the founder of Microsoft?");
  strcpy(exam.answers[8], "Bill Gates");
  strcpy(exam.questions[9], "What is the name of the inventor of the telephone?");
  strcpy(exam.answers[9], "Alexander Graham Bell");

  // Create the server socket
  int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set the server socket to be reusable
  int reuseaddr = 1;
  if (setsockopt(server_sockfd, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr)) == -1) {
    perror("setsockopt");
    return EXIT_FAILURE;
  }

  // Bind the server socket to the address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);
  if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_sockfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  while (1) {
    // Accept an incoming connection
    client_t client;
    socklen_t client_len = sizeof(client.addr);
    client.sockfd = accept(server_sockfd, (struct sockaddr *)&client.addr, &client_len);
    if (client.sockfd == -1) {
      perror("accept");
      continue;
    }

    // Create a thread to handle the client
    pthread_t thread;
    if (pthread_create(&thread, NULL, handle_client, &client) != 0) {
      perror("pthread_create");
      close(client.sockfd);
      continue;
    }

    // Detach the thread so that it can run independently
    pthread_detach(thread);
  }

  // Close the server socket
  close(server_sockfd);

  return EXIT_SUCCESS;
}