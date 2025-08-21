//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_LENGTH 256

void fetch_cpu_usage() {
    FILE *fp;
    char buffer[MAX_LENGTH];

    printf("\n Welcome to the CPU MonitoRama, where we take CPU usage seriously... but not too seriously! 🎉\n");
    sleep(1);
    printf(" Let's check out how our CPU is feeling today...\n");
    
    // Command to fetch CPU usage
    fp = popen("top -bn1 | grep 'Cpu(s)'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    // Read output a line at a time and print it
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf(" CPU status: %s", buffer);
    }

    // Close the command stream
    pclose(fp);
}

void display_reminder() {
    printf("\n Fun CPU Fact: Did you know? A CPU is basically a very busy bee buzzing around its garden of tasks! 🐝💻\n");
}

void check_cpu_usage() {
    for (int i = 0; i < 5; i++) {
        fetch_cpu_usage();
        display_reminder();
        sleep(3); // wait 3 seconds before checking again
    }
    printf("\n That's enough CPU monitoring for today! The CPU has feelings too... 😅\n");
}

int main() {
    printf(" CPU MonitoRama Initialized! Let's get ready to rumble with those CPU cycles! 🥳🎊\n");
    check_cpu_usage();
    printf(" Thanks for joining us in this CPU roller-coaster ride! 🎢 Until next time, keep calm and CPU on! 👨‍💻👩‍💻\n");
    return 0;
}