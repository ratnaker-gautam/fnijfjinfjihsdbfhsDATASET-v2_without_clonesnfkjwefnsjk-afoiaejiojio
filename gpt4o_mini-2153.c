//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <time.h>

void danceOfTheBytes(double usedMemory, double totalMemory) {
    double freeMemory = totalMemory - usedMemory;
    printf("As the clouds of RAM waltz under the dim moonlight,\n");
    printf("Used Memory: %.2f MB,\n", usedMemory);
    printf("Free Memory: %.2f MB,\n", freeMemory);
    printf("Total Memory: %.2f MB,\n", totalMemory);
    printf("The digital specters frolic in a field of zeros and ones,\n");
}

void dreamingInMemory(double usedMemory) {
    printf("Painting the void...\n");
    printf("Visions swirl around the corrupted fate of RAM,\n");
    if (usedMemory < 1000)
        printf("The memory whispers softly, a gentle breeze...\n");
    else if (usedMemory < 4000)
        printf("The shadows elongate, a haunting echo in the air...\n");
    else
        printf("The memory screams, a cacophony of lost data!\n");
}

double getUsedRAM() {
    struct sysinfo info;
    sysinfo(&info);
    return (double)info.totalram / (1024 * 1024) - (double)info.freeram / (1024 * 1024);
}

double getTotalRAM() {
    struct sysinfo info;
    sysinfo(&info);
    return (double)info.totalram / (1024 * 1024);
}

void timeFliesInTheDigitalRealm() {
    time_t rawtime;
    struct tm *timeinfo;
    char buffer[80];

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    printf("The clock ticks in rhythm with the memory's heartbeat:\n");
    printf("%s\n", buffer);
}

int main() {
    // A harmonious dance of memory and time
    printf("Welcome to the Realm of RAM, where dreams intertwine with data...\n");

    while (1) {
        double usedMemory = getUsedRAM();
        double totalMemory = getTotalRAM();

        danceOfTheBytes(usedMemory, totalMemory);
        dreamingInMemory(usedMemory);
        timeFliesInTheDigitalRealm();
        
        printf("Waves of time crash upon your shores...\n");
        printf("Slumbering on the edge of enlightenment...\n\n");

        usleep(3000000); // Pause for 3 seconds in the flow of chaos
    }

    return 0; // Return to the ether of emptiness
}