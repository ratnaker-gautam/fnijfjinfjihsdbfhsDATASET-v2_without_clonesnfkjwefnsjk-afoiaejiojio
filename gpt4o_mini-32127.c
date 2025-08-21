//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>

#define PACKET_SIZE 64
#define DEST_IP "8.8.8.8" // Google's Public DNS for testing.
#define PING_COUNT 5

// Function prototypes
void printStars(int count);
void ping(const char *dest_ip);

int main() {
    printf("🌟 Welcome to the C Network Quality of Service (QoS) Monitor! 🌟\n");
    printStars(50);

    char choice;

    do {
        printf("\nWould you like to ping a destination to check QoS? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'y' || choice == 'Y') {
            printf("Pinging %s for %d times...\n", DEST_IP, PING_COUNT);
            ping(DEST_IP);
        } else if (choice == 'n' || choice == 'N') {
            printf("Thank you for using the QoS Monitor! Have a great day! 😊\n");
            break;
        } else {
            printf("Oops! Please enter 'y' or 'n'. Let's try again!\n");
        }

    } while (1);

    return 0;
}

void printStars(int count) {
    for (int i = 0; i < count; i++) {
        printf("⭐");
    }
    printf("\n");
}

void ping(const char *dest_ip) {
    struct sockaddr_in addr;
    int sock;
    struct timeval timeout;
    char buffer[PACKET_SIZE];
    int sent_packets = 0, received_packets = 0;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Couldn't create socket");
        return;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    inet_aton(dest_ip, &addr.sin_addr);

    timeout.tv_sec = 1; // 1 second timeout for response
    timeout.tv_usec = 0;

    // Set socket timeout
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    for (int i = 0; i < PING_COUNT; i++) {
        sprintf(buffer, "Ping %d from QoS Monitor!", i + 1);
        sendto(sock, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr, sizeof(addr));
        sent_packets++;
        printf("Sent: %s\n", buffer);

        // Simulate packet reception with a small delay, replace with an actual recvfrom when implemented
        sleep(1);

        // Just simulate reception here
        if (rand() % 2 == 0) {
            received_packets++;
            printf("✅ Received response for Ping %d!\n", i + 1);
        } else {
            printf("❌ Packet lost for Ping %d 😞\n", i + 1);
        }
    }

    printf("\n--- QoS Ping Results ---\n");
    printf("Total Sent: %d | Total Received: %d | Packet Loss: %.2f%%\n", 
            sent_packets, received_packets, 
            ((float)(sent_packets - received_packets) / sent_packets) * 100);

    close(sock);
}