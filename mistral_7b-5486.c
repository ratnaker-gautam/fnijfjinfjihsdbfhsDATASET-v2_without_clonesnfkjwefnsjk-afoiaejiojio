//MISTRAL-7B DATASET v1.0 Category: Intrusion detection system ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_BUFFER 1024
#define MAX_STATES 5

typedef struct {
    char state;
    char *name;
} State;

State states[MAX_STATES] = {
    {'N', "Normal"},
    {'A', "Anomaly1"},
    {'B', "Anomaly2"},
    {'C', "Anomaly3"},
    {'D', "Alert"}
};

int main(int argc, char const *argv[]) {
    int sockfd, new_sockfd, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[MAX_BUFFER] = {0};
    char *token;
    int state = 'N';

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d\n", PORT);

    while (1) {
        if ((new_sockfd = accept(sockfd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection, IP: %s, Port: %d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        valread = read(new_sockfd, buffer, MAX_BUFFER);
        buffer[valread] = '\0';

        printf("Received packet: %s\n", buffer);

        token = strtok(buffer, " ");
        if (strcmp(token, "GET") == 0) {
            state = 'A';
        } else if (strcmp(token, "POST") == 0) {
            state = 'B';
        } else if (strcmp(token, "DELETE") == 0) {
            state = 'C';
        } else {
            state = 'N';
        }

        printf("Current state: %s\n", states[state].name);

        send(new_sockfd, states[state].name, strlen(states[state].name), 0);

        close(new_sockfd);
    }

    return 0;
}