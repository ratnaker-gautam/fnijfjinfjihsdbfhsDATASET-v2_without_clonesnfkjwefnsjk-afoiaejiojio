//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_LATENCY 100 // ms
#define MAX_LOSS 5      // percent

typedef struct {
    char* name;
    int latency;
    int packetLoss;
} QoS;

// Function to simulate the network monitoring
void monitorNetwork(QoS* romeo, QoS* juliet) {
    printf("Oh, sweet Romeo, dost thou see the network divine?\n");
    printf("Alas! Fair Juliet, the conditions sway like a tempest!\n");

    if (juliet->latency > MAX_LATENCY) {
        printf("Beware! The latency to my Juliet is: %d ms\n", juliet->latency);
        printf("This cruel delay doth pain my heart! Your love is too far!\n");
    } else {
        printf("Thy latency, fair Juliet, is but a gentle breeze: %d ms\n", juliet->latency);
    }

    if (juliet->packetLoss > MAX_LOSS) {
        printf("Oh no! Packet loss hath claimed my messages: %d%% lost!\n", juliet->packetLoss);
        printf("Unrequited, the whispers of our hearts are lost to the void!\n");
    } else {
        printf("The messages flow freely, %d%% loss, a love most certain!\n", juliet->packetLoss);
    }
}

int main() {
    // Create instances of Romeo and Juliet
    QoS romeo;
    romeo.name = "Romeo";
    romeo.latency = 30;       // Example value
    romeo.packetLoss = 2;     // Example value

    QoS juliet;
    juliet.name = "Juliet";
    
    // Simulate changing network conditions
    srand(time(NULL)); // Seed the random number generator

    for (int i = 0; i < 5; i++) {
        // Randomize Juliet's QoS properties to simulate network fluctuation
        juliet.latency = rand() % 200;      // Random latency from 0 to 199 ms
        juliet.packetLoss = rand() % 10;    // Random packet loss from 0 to 9%

        // Call the monitoring function
        monitorNetwork(&romeo, &juliet);
        printf("\n--- A moment passes, and love endures ---\n\n");

        // Wait before the next check
        sleep(2);
    }

    printf("Alas, our love endures the trials of the network.\n");
    printf("Let time, like a digital current, flow on with our hearts entwined!\n");

    return 0;
}