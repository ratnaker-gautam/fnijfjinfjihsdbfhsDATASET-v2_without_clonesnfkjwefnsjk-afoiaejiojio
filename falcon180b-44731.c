//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024

//Struct to hold the data received from the server
struct data {
    char message[MAX];
};

//Function to send data to the server
int send_data(int sock, char* message) {
    struct data data;
    strcpy(data.message, message);
    send(sock, &data, sizeof(data), 0);
    return 0;
}

//Function to receive data from the server
int recv_data(int sock, char* buffer) {
    struct data data;
    memset(&data, 0, sizeof(data));
    recv(sock, &data, sizeof(data), 0);
    strcpy(buffer, data.message);
    return 0;
}

//Function to establish a connection with the server
int connect_to_server() {
    int sock;
    struct sockaddr_in server;

    //Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(PORT);

    //Connect to server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    return sock;
}

//Main function to control the remote control vehicle
int main() {
    int sock;
    char message[MAX];
    char buffer[MAX];

    //Establish connection with the server
    sock = connect_to_server();

    //Send commands to the server to control the remote control vehicle
    while (1) {
        printf("Enter command: ");
        fgets(message, MAX, stdin);
        send_data(sock, message);
        recv_data(sock, buffer);
        printf("Server response: %s\n", buffer);
    }

    close(sock);
    return 0;
}