//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX_PACKETS 1000
#define MAX_PACKET_SIZE 1024

typedef struct {
    int packet_size;
    int time_sent;
    int time_received;
} packet_t;

void send_packet(int sockfd, char *buf, int packet_size) {
    int n;
    if ((n = send(sockfd, buf, packet_size, 0)) < 0) {
        perror("send");
        exit(1);
    }
}

void recv_packet(int sockfd, char *buf, int packet_size) {
    int n;
    if ((n = recv(sockfd, buf, packet_size, 0)) < 0) {
        perror("recv");
        exit(1);
    }
}

void send_and_receive_packet(int sockfd, char *buf, int packet_size) {
    send_packet(sockfd, buf, packet_size);
    recv_packet(sockfd, buf, packet_size);
}

int main() {
    int sockfd, portno, n, i;
    socklen_t clilen;
    char *buf;
    struct sockaddr_in server_addr, client_addr;
    packet_t packets[MAX_PACKETS];

    portno = 5000;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sockfd, 5);
    clilen = sizeof(client_addr);

    while (1) {
        int client_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &clilen);
        if (client_sockfd < 0) {
            perror("accept");
            exit(1);
        }

        // send and receive packets
        for (i = 0; i < MAX_PACKETS; i++) {
            packets[i].packet_size = rand() % MAX_PACKET_SIZE;
            packets[i].time_sent = time(NULL);
            send_and_receive_packet(client_sockfd, buf, packets[i].packet_size);
            packets[i].time_received = time(NULL);
        }

        // calculate and print QoS metrics
        int total_time = 0;
        for (i = 0; i < MAX_PACKETS; i++) {
            total_time += packets[i].time_received - packets[i].time_sent;
        }
        float avg_time = (float) total_time / MAX_PACKETS;
        printf("Average time: %f seconds\n", avg_time);

        int max_time = 0;
        for (i = 0; i < MAX_PACKETS; i++) {
            if (packets[i].time_received - packets[i].time_sent > max_time) {
                max_time = packets[i].time_received - packets[i].time_sent;
            }
        }
        printf("Max time: %d seconds\n", max_time);

        int min_time = 0;
        for (i = 0; i < MAX_PACKETS; i++) {
            if (packets[i].time_received - packets[i].time_sent < min_time) {
                min_time = packets[i].time_received - packets[i].time_sent;
            }
        }
        printf("Min time: %d seconds\n", min_time);

        close(client_sockfd);
    }

    close(sockfd);

    return 0;
}