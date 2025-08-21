//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Vote server port
#define PORT 5000

// Maximum number of candidates
#define MAX_CANDIDATES 10

// Maximum number of voters
#define MAX_VOTERS 100

// Vote server address
#define SERVER_ADDR "127.0.0.1"

// Candidate names
char *candidates[] = {"Alice", "Bob", "Charlie", "Dave", "Eve", "Frank", "George", "Helen", "Ian", "Jack"};

// Voter names
char *voters[] = {"Voter1", "Voter2", "Voter3", "Voter4", "Voter5", "Voter6", "Voter7", "Voter8", "Voter9", "Voter10"};

// Candidate votes
int votes[MAX_CANDIDATES];

// Voter status
int voted[MAX_VOTERS];

// Mutex for protecting shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Vote server function
void *vote_server(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[1024];
    int n;

    // Receive voter name
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
        perror("recv");
        exit(1);
    }

    // Check if voter has already voted
    int voter_id = -1;
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(buffer, voters[i]) == 0) {
            voter_id = i;
            break;
        }
    }

    if (voter_id == -1) {
        // Voter not found
        strcpy(buffer, "Error: Voter not found");
        send(sockfd, buffer, strlen(buffer), 0);
        close(sockfd);
        return NULL;
    }

    if (voted[voter_id]) {
        // Voter has already voted
        strcpy(buffer, "Error: Voter has already voted");
        send(sockfd, buffer, strlen(buffer), 0);
        close(sockfd);
        return NULL;
    }

    // Receive candidate name
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
        perror("recv");
        exit(1);
    }

    // Find candidate id
    int candidate_id = -1;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(buffer, candidates[i]) == 0) {
            candidate_id = i;
            break;
        }
    }

    if (candidate_id == -1) {
        // Candidate not found
        strcpy(buffer, "Error: Candidate not found");
        send(sockfd, buffer, strlen(buffer), 0);
        close(sockfd);
        return NULL;
    }

    // Lock mutex
    pthread_mutex_lock(&mutex);

    // Increment candidate vote count
    votes[candidate_id]++;

    // Mark voter as having voted
    voted[voter_id] = 1;

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    // Send success message
    strcpy(buffer, "Success: Vote recorded");
    send(sockfd, buffer, strlen(buffer), 0);
    close(sockfd);

    return NULL;
}

int main() {
    int sockfd, newsockfd, port;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    pthread_t thread;

    // Create vote server socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set vote server port
    port = PORT;

    // Set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    serv_addr.sin_port = htons(port);

    // Bind vote server socket to address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for vote server connections
    listen(sockfd, 5);

    while (1) {
        // Accept vote server connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            exit(1);
        }

        // Create thread to handle vote server connection
        pthread_create(&thread, NULL, vote_server, &newsockfd);
    }

    // Close vote server socket
    close(sockfd);

    return 0;
}