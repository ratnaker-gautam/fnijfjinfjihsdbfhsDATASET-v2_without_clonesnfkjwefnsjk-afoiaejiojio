//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// A declaration of the noble structure
typedef struct {
    char name[50];      // The name of our wireless connection
    int strength;       // The strength of the signal
} WiFiSignal;

// Function to simulate receiving WiFi signals
WiFiSignal receiveSignal(char *name, int strength) {
    WiFiSignal signal;
    strncpy(signal.name, name, sizeof(signal.name) - 1);
    signal.name[sizeof(signal.name) - 1] = '\0';
    signal.strength = strength;
    return signal;
}

// A function to portray the beauty of the signal's strength
void analyzeSignal(WiFiSignal signal) {
    printf("O, what light through yonder window breaks?\n");
    printf("The WiFi signal of %s dost shine!\n", signal.name);
    
    if (signal.strength >= 75) {
        printf("With strength so bold, 'tis surely divine!\n");
    } else if (signal.strength >= 50) {
        printf("A bright signal, though less than sublime!\n");
    } else if (signal.strength >= 25) {
        printf("Alas, my dear, a signal rather weak,\n");
    } else {
        printf("A wretched signal, I cannot even speak!\n");
    }
}

// A fateful encounter that checks for multiple signals
void encounterSignals() {
    WiFiSignal signals[5];
    
    // Our noble signals approach
    signals[0] = receiveSignal("VeronaNet", 85);
    signals[1] = receiveSignal("CapuletWiFi", 60);
    signals[2] = receiveSignal("MontagueNet", 20);
    signals[3] = receiveSignal("StarCrossed", 40);
    signals[4] = receiveSignal("TrueLoveWiFi", 90);
    
    // The prince of signal strength bestows his judgment
    printf("\nA gathering of signals fair:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s: strength %d\n", signals[i].name, signals[i].strength);
        analyzeSignal(signals[i]);
    }
}

int main() {
    printf("In fair Verona, where we set our scene,\n");
    printf("We seek the WiFi signals, pure and keen.\n");
    
    encounterSignals();

    printf("\nThus concludes our tale of strength and woe,\n");
    printf("In search of WiFi love, we always go.\n");
    
    return 0;
}