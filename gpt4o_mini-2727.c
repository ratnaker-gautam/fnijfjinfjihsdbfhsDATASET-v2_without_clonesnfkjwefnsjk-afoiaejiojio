//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define SERVER_IP "127.0.0.1"  // Change this to the server IP
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024
#define FILE_SIZE 10*1024*1024 // 10MB

typedef struct {
    double download_speed;
    double upload_speed;
} SpeedTestResults;

void *download_speed_test(void *results);
void *upload_speed_test(void *results);
void generate_random_file(const char *filename);

int main() {
    SpeedTestResults results;
    memset(&results, 0, sizeof(results));

    pthread_t download_thread, upload_thread;

    // Start download and upload speed tests concurrently
    if (pthread_create(&download_thread, NULL, download_speed_test, (void *)&results) != 0) {
        fprintf(stderr, "Failed to create download thread\n");
        return 1;
    }

    if (pthread_create(&upload_thread, NULL, upload_speed_test, (void *)&results) != 0) {
        fprintf(stderr, "Failed to create upload thread\n");
        return 1;
    }

    pthread_join(download_thread, NULL);
    pthread_join(upload_thread, NULL);

    printf("Download Speed: %.2f Mbps\n", results.download_speed);
    printf("Upload Speed: %.2f Mbps\n", results.upload_speed);

    return 0;
}

void *download_speed_test(void *results) {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    FILE *file;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    server.sin_addr.s_addr = inet_addr(SERVER_IP);
    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connect failed");
        close(sock);
        pthread_exit(NULL);
    }

    // Create file to store incoming data
    file = fopen("downloaded_file", "wb");
    if (!file) {
        perror("File creation failed");
        close(sock);
        pthread_exit(NULL);
    }

    size_t total_bytes = 0;
    time_t start_time = time(NULL);
    ssize_t bytes_received;

    // Receiving data
    while ((bytes_received = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        fwrite(buffer, sizeof(char), bytes_received, file);
        total_bytes += bytes_received;
    }

    if (bytes_received < 0) {
        perror("Receive failed");
    }

    fclose(file);
    close(sock);
    
    // Calculate download speed
    time_t end_time = time(NULL);
    double duration = difftime(end_time, start_time);
    if (duration > 0) {
        ((SpeedTestResults *)results)->download_speed = (total_bytes * 8) / (duration * 1000000); // Mbps
    }
    
    pthread_exit(NULL);
}

void *upload_speed_test(void *results) {
    int sock;
    struct sockaddr_in server;
    char *buffer;
    FILE *file;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    server.sin_addr.s_addr = inet_addr(SERVER_IP);
    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connect failed");
        close(sock);
        pthread_exit(NULL);
    }

    generate_random_file("upload_file");

    // Open file to upload
    file = fopen("upload_file", "rb");
    if (!file) {
        perror("File open failed");
        close(sock);
        pthread_exit(NULL);
    }

    buffer = (char *)malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(file);
        close(sock);
        pthread_exit(NULL);
    }

    size_t total_bytes = 0;
    time_t start_time = time(NULL);
    ssize_t bytes_read;

    // Uploading data
    while ((bytes_read = fread(buffer, sizeof(char), BUFFER_SIZE, file)) > 0) {
        send(sock, buffer, bytes_read, 0);
        total_bytes += bytes_read;
    }

    fclose(file);
    free(buffer);
    close(sock);

    // Calculate upload speed
    time_t end_time = time(NULL);
    double duration = difftime(end_time, start_time);
    if (duration > 0) {
        ((SpeedTestResults *)results)->upload_speed = (total_bytes * 8) / (duration * 1000000); // Mbps
    }

    pthread_exit(NULL);
}

void generate_random_file(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file) {
        char *buffer = (char *)malloc(FILE_SIZE);
        for (size_t i = 0; i < FILE_SIZE; ++i) {
            buffer[i] = rand() % 256; // Random byte
        }
        fwrite(buffer, sizeof(char), FILE_SIZE, file);
        free(buffer);
        fclose(file);
    } else {
        perror("Could not create random file");
    }
}