//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024

void romantic_message(char *message) {
    time_t t;
    time(&t);
    struct tm *tm_info = localtime(&t);
    
    char time_buffer[26];
    strftime(time_buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    
    printf("\n[%s] Sweetheart, the Quality of Service is as fragile as our love: %s\n", time_buffer, message);
}

void monitor_qos(const char *ip_address, int port){
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        romantic_message("I can’t connect to you, my love!");
        return;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

    // Send a message to the server for monitoring
    int n;
    socklen_t len;
    const char *qos_message = "Can you hear my heart sing?";
    sendto(sock, qos_message, strlen(qos_message), MSG_CONFIRM, (const struct sockaddr *) &server_addr, sizeof(server_addr));
    
    // Receive the response
    len = sizeof(server_addr);
    n = recvfrom(sock, buffer, BUFFER_SIZE, MSG_WAITALL, (struct sockaddr *) &server_addr, &len);
    buffer[n] = '\0';
    
    romantic_message(buffer);
    
    // Close the socket
    close(sock);
}

void love_quotes() {
    const char *quotes[] = {
        "Love is composed of a single soul inhabiting two bodies.",
        "The best thing to hold onto in life is each other.",
        "When I saw you, I fell in love, and you smiled because you knew.",
        "Love all, trust a few, do wrong to none.",
        "I have waited for this opportunity for more than half a century, to repeat to you once again my vow of eternal fidelity and everlasting love."
    };
    srand(time(NULL));
    int random_index = rand() % (sizeof(quotes) / sizeof(quotes[0]));
    printf("Here is a quote for you: '%s'\n", quotes[random_index]);
}

int main() {
    printf("Welcome to the Romantic QoS Monitor, where love meets technology.\n");
    
    const char *ip = "127.0.0.1"; // Replace this with the desired IP address
    int port = 8080; // Change to the desired port

    while (1) {
        monitor_qos(ip, port);
        love_quotes();
        sleep(10); // Wait for 10 seconds before next check
    }

    return 0;
}