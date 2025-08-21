//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to create a socket
int create_socket() {
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    return sockfd;
}

// Function to get the IP address
char* get_ip_address() {
    char ip[INET_ADDRSTRLEN];
    struct in_addr local_ip;
    local_ip.s_addr = inet_addr("127.0.0.1");
    inet_ntop(AF_INET, &local_ip, ip, sizeof(ip));
    return ip;
}

// Function to get the port number
int get_port_number() {
    return 8080;
}

// Function to connect to the server
int connect_to_server(int sockfd, char* ip, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);
    connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    return sockfd;
}

// Function to send data to the server
int send_data(int sockfd, char* data, int len) {
    return send(sockfd, data, len, 0);
}

// Function to receive data from the server
int receive_data(int sockfd, char* buffer, int len) {
    return recv(sockfd, buffer, len, 0);
}

// Function to close the socket
void close_socket(int sockfd) {
    close(sockfd);
}

int main() {
    int sockfd = create_socket();
    char ip[INET_ADDRSTRLEN];
    char buffer[1024];

    printf("Local IP: %s\n", get_ip_address());
    printf("Local Port: %d\n", get_port_number());

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(get_port_number());
    inet_pton(AF_INET, get_ip_address(), &server_addr.sin_addr);

    sockfd = connect_to_server(sockfd, get_ip_address(), get_port_number());

    printf("Connected to server\n");

    while (1) {
        printf("Enter message to send: ");
        fgets(buffer, sizeof(buffer), stdin);
        send_data(sockfd, buffer, strlen(buffer));

        printf("Received data from server: %s\n", buffer);
        receive_data(sockfd, buffer, sizeof(buffer));
        printf("Received data: %s\n", buffer);
    }

    close_socket(sockfd);
    return 0;
}