//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256

void parseRAMUsage(const char *line) {
    char *token;
    int value;

    // Split the line into tokens and extract the relevant information
    if (strncmp(line, "MemTotal:", 9) == 0) {
        token = strtok(line, " ");
        for (int i = 0; i < 2; i++) { // Skip the first two tokens
            token = strtok(NULL, " ");
        }
        value = atoi(token);
        printf("Total RAM: %d kB\n", value);
    } else if (strncmp(line, "MemFree:", 8) == 0) {
        token = strtok(line, " ");
        for (int i = 0; i < 2; i++) { // Skip the first two tokens
            token = strtok(NULL, " ");
        }
        value = atoi(token);
        printf("Free RAM: %d kB\n", value);
    } else if (strncmp(line, "Buffers:", 8) == 0) {
        token = strtok(line, " ");
        for (int i = 0; i < 2; i++) { // Skip the first two tokens
            token = strtok(NULL, " ");
        }
        value = atoi(token);
        printf("Buffers RAM: %d kB\n", value);
    } else if (strncmp(line, "Cached:", 7) == 0) {
        token = strtok(line, " ");
        for (int i = 0; i < 2; i++) { // Skip the first two tokens
            token = strtok(NULL, " ");
        }
        value = atoi(token);
        printf("Cached RAM: %d kB\n", value);
    }
}

void detectRAMDetails() {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    // Open the /proc/meminfo file to read RAM information
    if ((fp = fopen("/proc/meminfo", "r")) == NULL) {
        fprintf(stderr, "Sherlock: The case is afoot! Unable to open /proc/meminfo!\n");
        exit(EXIT_FAILURE);
    }

    // Process each line to get RAM details
    while (fgets(buffer, sizeof(buffer), fp)) {
        parseRAMUsage(buffer);
    }

    fclose(fp);
}

void displayUsageInstructions() {
    printf("Greetings, dear user! You have chosen to monitor system RAM usage.\n");
    printf("This marvelous program will unveil the secrets of your memory allocation.\n");
    printf("Engage your critical faculties, as we embark on this enlightening journey.\n\n");
    printf("Command: ./ram_usage_monitor\n");
    printf("Enjoy your mental exercise, and may your deductions be ever sharp!\n");
}

int main(int argc, char *argv[]) {
    printf("Elementary, my dear Watson! Welcome to the RAM Usage Monitor.\n\n");
  
    displayUsageInstructions();
    
    // Monitoring RAM details
    detectRAMDetails();

    printf("\nAnd thus, we conclude our investigation into the realm of RAM.\n");
    return EXIT_SUCCESS;
}