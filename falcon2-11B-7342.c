//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

struct timeval start_time, end_time;
int total_bytes_sent = 0, total_bytes_received = 0;

void qos_monitor(int sockfd, struct sockaddr_in client_addr, int client_len) {
    char buffer[1024];
    int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received > 0) {
        total_bytes_received += bytes_received;
        gettimeofday(&end_time, NULL);
        double duration = ((end_time.tv_sec - start_time.tv_sec) * 1000000 +
                            (end_time.tv_usec - start_time.tv_usec));
        printf("Received %d bytes in %lf seconds\n", bytes_received, duration);
        gettimeofday(&start_time, NULL);
    } else if (bytes_received == 0) {
        printf("Connection closed by the client\n");
    } else {
        printf("Error receiving data\n");
    }
}

int main(int argc, char *argv[]) {
    int sockfd, client_len;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(50000);
    client_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr));

    listen(sockfd, 5);

    client_len = sizeof(client_addr);
    client_addr_len = sizeof(client_addr);
    sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (sockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    gettimeofday(&start_time, NULL);

    qos_monitor(sockfd, client_addr, client_len);

    close(sockfd);

    return 0;
}