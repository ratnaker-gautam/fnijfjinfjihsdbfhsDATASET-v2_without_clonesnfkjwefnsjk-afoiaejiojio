//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5555

struct robot_state {
    int x;
    int y;
    int theta;
};

struct robot_command {
    int dx;
    int dy;
    int dtheta;
};

void *control_thread(void *arg) {
    int sockfd = *(int *)arg;
    struct robot_command command;
    while (1) {
        recvfrom(sockfd, &command, sizeof(command), 0, NULL, NULL);
        // Process command
        printf("Received command: dx=%d, dy=%d, dtheta=%d\n", command.dx, command.dy, command.dtheta);
        // Send updated state
        struct robot_state state;
        state.x = 0;
        state.y = 0;
        state.theta = 0;
        sendto(sockfd, &state, sizeof(state), 0, NULL, NULL);
    }
    return NULL;
}

int main() {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    pthread_t control_tid;
    pthread_create(&control_tid, NULL, control_thread, &sockfd);
    while (1) {
        // Do other stuff
    }
    pthread_join(control_tid, NULL);
    close(sockfd);
    return 0;
}