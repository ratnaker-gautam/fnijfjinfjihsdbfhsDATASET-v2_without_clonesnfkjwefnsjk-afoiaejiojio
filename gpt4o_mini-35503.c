//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <math.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_DATA 100

pthread_mutex_t lock;
int client_count = 0;

void *client_handler(void *client_socket);
void calculate_statistics(int *data, int count, double *mean, double *median, int *mode);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    pthread_mutex_init(&lock, NULL);
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        
        pthread_mutex_lock(&lock);
        client_count++;
        printf("New connection, client count: %d\n", client_count);
        pthread_mutex_unlock(&lock);
        
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, client_handler, (void*)&new_socket) < 0) {
            perror("could not create thread");
            exit(EXIT_FAILURE);
        }
        
        pthread_detach(thread_id); // Automatically reclaim resources
    }
    
    pthread_mutex_destroy(&lock);
    return 0;
}

void *client_handler(void *client_socket) {
    int sock = *(int*)client_socket;
    int data[MAX_DATA];
    int count;
    
    recv(sock, &count, sizeof(int), 0);
    recv(sock, data, sizeof(int) * count, 0);
    
    double mean, median;
    int mode;
    
    calculate_statistics(data, count, &mean, &median, &mode);
    
    send(sock, &mean, sizeof(double), 0);
    send(sock, &median, sizeof(double), 0);
    send(sock, &mode, sizeof(int), 0);
    
    close(sock);
    
    pthread_mutex_lock(&lock);
    client_count--;
    printf("Client disconnected, client count: %d\n", client_count);
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

void calculate_statistics(int *data, int count, double *mean, double *median, int *mode) {
    // Calculate mean
    int sum = 0;
    for (int i = 0; i < count; i++) {
        sum += data[i];
    }
    *mean = sum / (double)count;
    
    // Calculate median
    int temp[MAX_DATA];
    memcpy(temp, data, sizeof(int) * count);
    qsort(temp, count, sizeof(int), (__compar_fn_t)strcmp);
    if (count % 2 == 0) {
        *median = (temp[count/2 - 1] + temp[count/2]) / 2.0;
    } else {
        *median = temp[count/2];
    }
    
    // Calculate mode
    int freq[MAX_DATA] = {0};
    for (int i = 0; i < count; i++) {
        freq[data[i]]++;
    }
    int max_freq = 0;
    for (int i = 0; i < MAX_DATA; i++) {
        if (freq[i] > max_freq) {
            max_freq = freq[i];
            *mode = i;
        }
    }
}