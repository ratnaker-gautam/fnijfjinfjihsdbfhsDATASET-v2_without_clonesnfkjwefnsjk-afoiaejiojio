//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <pthread.h>

#define MAX 1024
#define TRUE 1
#define FALSE 0

//Function to create a socket
int create_socket(char* path) {
    int sockfd = socket(AF_UNIX, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    struct sockaddr_un server_addr;
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, path);
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

//Function to send data
void* send_data(void* arg) {
    char* message = (char*)arg;
    int sockfd = *(int*)message;
    send(sockfd, message+sizeof(int), strlen(message+sizeof(int)), 0);
    close(sockfd);
    free(message);
    return NULL;
}

//Function to receive data
void* receive_data(void* arg) {
    char* buffer = (char*)malloc(MAX);
    int sockfd = *(int*)arg;
    int bytes_received = recv(sockfd, buffer, MAX, 0);
    if (bytes_received <= 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }
    buffer[bytes_received] = '\0';
    printf("Received message: %s\n", buffer);
    free(buffer);
    return NULL;
}

int main() {
    pthread_t send_thread, receive_thread;
    char buffer[MAX];
    int sockfd = create_socket("test.sock");
    printf("Socket created\n");
    while(TRUE) {
        printf("Enter message: ");
        fgets(buffer, MAX, stdin);
        pthread_create(&send_thread, NULL, send_data, (void*)&sockfd);
        pthread_create(&receive_thread, NULL, receive_data, (void*)&sockfd);
        pthread_join(send_thread, NULL);
        pthread_join(receive_thread, NULL);
    }
    return 0;
}