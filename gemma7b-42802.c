//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_VOTES 10

typedef struct Voter {
  char name[20];
  int vote;
} Voter;

void initVoters(Voter *voters, int numVoters) {
  for (int i = 0; i < numVoters; i++) {
    voters[i].vote = 0;
  }
}

int main() {
  int numVoters = 10;
  Voter voters[numVoters];
  initVoters(voters, numVoters);

  // Set up UDP socket
  int sockfd;
  struct sockaddr_in server_addr;
  sockfd = socket(AF_INET, SOCK_DGRAM, htons(5000));
  server_addr.sin_port = htons(5000);
  server_addr.sin_family = AF_INET;
  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Listen for votes
  while (1) {
    char buf[1024];
    recvfrom(sockfd, buf, 1024, 0, NULL, NULL);

    // Parse vote
    Voter voter;
    strcpy(voter.name, buf);
    voter.vote = atoi(buf + strlen(voter.name) + 1);

    // Record vote
    for (int i = 0; i < numVoters; i++) {
      if (strcmp(voter.name, voters[i].name) == 0) {
        voters[i].vote = voter.vote;
      }
    }
  }

  // Print results
  for (int i = 0; i < numVoters; i++) {
    printf("%s voted %d\n", voters[i].name, voters[i].vote);
  }

  return 0;
}