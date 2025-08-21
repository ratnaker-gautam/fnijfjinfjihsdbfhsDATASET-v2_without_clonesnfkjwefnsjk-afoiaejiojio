//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#define PORT 8080

typedef struct robot_t {
    int x;
    int y;
    char direction;
} robot_t;

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    robot_t robot;

    // Initialize robot
    robot.x = 0;
    robot.y = 0;
    robot.direction = 'N';

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind socket
    server_addr.sin_port = htons(PORT);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting client");
        exit(1);
    }

    // Receive robot commands
    char command[1024];
    recv(newsockfd, command, 1024, 0);

    // Execute robot commands
    switch (command[0]) {
        case 'F':
            robot.direction = 'F';
            break;
        case 'B':
            robot.direction = 'B';
            break;
        case 'L':
            robot.direction = 'L';
            break;
        case 'R':
            robot.direction = 'R';
            break;
        case 'S':
            robot.direction = 'S';
            break;
    }

    // Send robot status
    char status[1024];
    status[0] = robot.direction;
    status[1] = robot.x;
    status[2] = robot.y;
    send(newsockfd, status, 1024, 0);

    // Close socket
    close(sockfd);
    close(newsockfd);

    return 0;
}