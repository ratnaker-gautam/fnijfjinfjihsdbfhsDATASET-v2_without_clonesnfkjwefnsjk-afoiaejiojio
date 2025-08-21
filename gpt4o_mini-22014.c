//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 512

char *fortunes[MAX_FORTUNES] = {
    "You will find happiness in unexpected places.",
    "Adventure awaits you around the corner.",
    "A friend will bring you news that will delight you.",
    "You will soon discover a hidden talent.",
    "Success is on your horizon, but trust your instincts.",
    "Joy is coming into your life.",
    "Your hard work will soon pay off.",
    "Take a break; nature will recharge your energy.",
    "You will meet someone special very soon.",
    "An important decision is coming your way."
};

void *generate_fortune(void *buffer) {
    int index = rand() % MAX_FORTUNES;
    snprintf((char *)buffer, BUFFER_SIZE, "%s", fortunes[index]);
    pthread_exit(NULL);
}

void print_fortune(const char *fortune) {
    printf("Your fortune: %s\n", fortune);
}

int main() {
    srand(time(NULL));
    char buffer[BUFFER_SIZE];

    pthread_t thread;
    char choice;

    while (1) {
        printf("Would you like to get a fortune? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear the input buffer
        if (choice == 'y' || choice == 'Y') {
            pthread_create(&thread, NULL, generate_fortune, (void *)buffer);
            pthread_join(thread, NULL); // Wait for the fortune to be generated
            print_fortune(buffer);
            // Simulate processing time
            usleep(500000);
        } else if (choice == 'n' || choice == 'N') {
            printf("Thank you for visiting the fortune teller!\n");
            break;
        } else {
            printf("Invalid choice. Please enter 'y' or 'n'.\n");
        }
    }

    return 0;
}