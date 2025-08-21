//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define URL "http://example.com" // Change this to the website you want to monitor
#define CHECK_INTERVAL 5          // Time interval in seconds
#define MAX_ATTEMPTS 3            // Number of attempts before declaring down

void clear_screen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}

void print_status(const char *status) {
    if (strcmp(status, "UP") == 0) {
        printf("\033[1;32m"); // Set text color to green
        printf("🎉 Hooray! The website is UP! 🎉\n");
    } else {
        printf("\033[1;31m"); // Set text color to red
        printf("😢 Oh no! The website is DOWN! 😢\n");
    }
    printf("\033[0m"); // Reset color
}

int check_website(const char *url) {
    char command[100];
    snprintf(command, sizeof(command), "curl -Is %s | head -n 1", url);
    
    // Execute the curl command and check the result
    int ret = system(command);
    return (ret == 0); // Returns 1 if the website is reachable, else returns 0
}

int main() {
    printf("🌐 Welcome to the Cheerful Website Uptime Monitor! 🌐\n");
    printf("We'll be monitoring %s every %d seconds.\n", URL, CHECK_INTERVAL);
    
    while (1) {
        clear_screen();
        printf("Checking the status of %s...\n", URL);
        
        int attempts = 0;
        int website_is_up = 0;

        // Retry logic
        while (attempts < MAX_ATTEMPTS) {
            if (check_website(URL)) {
                website_is_up = 1;
                break;
            }
            attempts++;
            printf("Attempt %d/%d failed. Retrying in %d seconds...\n",
                   attempts, MAX_ATTEMPTS, CHECK_INTERVAL);
            sleep(CHECK_INTERVAL); // Wait before rechecking
        }

        // Print the final status of the website
        if (website_is_up) {
            print_status("UP");
        } else {
            print_status("DOWN");
        }

        printf("Next check in %d seconds...\n", CHECK_INTERVAL);
        sleep(CHECK_INTERVAL); // Wait before the next full cycle
    }

    return 0; // Main function ends here, but it won't reach as the loop is infinite
}