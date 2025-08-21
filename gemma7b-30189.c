//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_VOTERS 10
#define MAX_CANDIDATES 5

typedef struct Voter {
    char name[20];
    int vote;
} Voter;

typedef struct Candidate {
    char name[20];
    int votes;
} Candidate;

int main() {
    int i, j, vote_count, server_fd, client_fd;
    char vote_message[100], candidate_message[100];
    struct Voter voters[MAX_VOTERS];
    struct Candidate candidates[MAX_CANDIDATES];

    // Initialize voters and candidates
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].name[0] = '\0';
        voters[i].vote = -1;
    }

    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (server_fd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    listen(server_fd, 10);

    // Receive votes
    while (1) {
        client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("Error accepting client");
            continue;
        }

        // Receive vote message
        recv(client_fd, vote_message, 100, 0);

        // Parse vote message
        vote_count = atoi(vote_message);
        for (i = 0; i < vote_count; i++) {
            strcpy(voters[i].name, vote_message);
            voters[i].vote = 1;
        }

        // Close client socket
        close(client_fd);
    }

    // Calculate and display results
    for (i = 0; i < MAX_CANDIDATES; i++) {
        for (j = 0; j < MAX_VOTERS; j++) {
            if (strcmp(candidates[i].name, voters[j].name) == 0) {
                candidates[i].votes++;
            }
        }

        printf("%s received %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}