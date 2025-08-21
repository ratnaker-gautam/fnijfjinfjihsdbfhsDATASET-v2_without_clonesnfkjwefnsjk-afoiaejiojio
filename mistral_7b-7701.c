//MISTRAL-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

// --- ENCHANTED NUMBERS ---
#define BUFFER_SIZE 1024
#define TEST_SIZE 1024 * 1024
#define PORT 8080

// --- MAGICAL VARIABLES ---
int sockfd;
struct sockaddr_in serv_addr;
char *server_ip = "127.0.0.1";
char buffer[BUFFER_SIZE];
char test_data[TEST_SIZE];
double start_time, end_time, elapsed_time;

// --- MYSTERIOUS FUNCTIONS ---
void initialize() {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(server_ip);
    serv_addr.sin_port = htons(PORT);

    connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
}

void send_test_data() {
    send(sockfd, test_data, strlen(test_data), 0);
}

void receive_response() {
    recv(sockfd, buffer, BUFFER_SIZE, 0);
}

void calculate_speed() {
    elapsed_time = (end_time - start_time) * 1000;
    double data_size = strlen(test_data);
    double speed = data_size / elapsed_time;
    printf("Internet Speed: %.2f bytes per second\n", speed);
}

// --- ENCHANTED MAIN ---
int main() {
    start_time = time(NULL);

    initialize();

    memset(test_data, 'A', TEST_SIZE);

    send_test_data();
    receive_response();

    end_time = time(NULL);

    calculate_speed();

    close(sockfd);

    return 0;
}