//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

struct file_data {
    char filename[20];
    char data[1000];
};

void send_file_data(int sockfd, struct file_data *file_data) {
    int bytes_sent = send(sockfd, file_data->data, strlen(file_data->data), 0);
    if (bytes_sent < 0) {
        perror("send");
        exit(1);
    }
    printf("Sent %d bytes\n", bytes_sent);
}

void receive_file_data(int sockfd, struct file_data *file_data) {
    int bytes_received = recv(sockfd, file_data->data, sizeof(file_data->data), 0);
    if (bytes_received < 0) {
        perror("recv");
        exit(1);
    }
    printf("Received %d bytes\n", bytes_received);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sockfd, 5);

    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    while (1) {
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sockfd < 0) {
            perror("accept");
            exit(1);
        }

        struct file_data file_data;
        memset(&file_data, 0, sizeof(file_data));
        strcpy(file_data.filename, "test.txt");
        strcpy(file_data.data, "This is a test file.\n");

        send_file_data(client_sockfd, &file_data);
        close(client_sockfd);
    }

    close(sockfd);
    return 0;
}