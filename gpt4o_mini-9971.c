//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEST_DURATION 5
#define MIN_SPEED 1
#define MAX_SPEED 100

typedef struct {
    char *name;
    float download_speed; // In Mbps
    float upload_speed;   // In Mbps
} User;

void display_speed_test_results(User *user) {
    printf("Ah, dear %s, let us rejoice in our digital union!\n", user->name);
    printf("Thy download speed dost surmount the heavens: %.2f Mbps\n", user->download_speed);
    printf("Thy upload speed dost ascend like a lark: %.2f Mbps\n", user->upload_speed);
    printf("Forsooth, we are connected, even across the digital divide!\n");
}

float simulate_speed_test() {
    // Simulate the speed test happening over MAX_TEST_DURATION seconds
    srand(time(NULL));
    return MIN_SPEED + (rand() % (MAX_SPEED - MIN_SPEED + 1)) + (rand() % 100) / 100.0;
}

int main() {
    User romeo;
    User juliet;

    romeo.name = "Romeo";
    juliet.name = "Juliet";

    printf("O, what light through yonder window breaks?\n");
    printf("It is the east, and Juliet is the sun...\n\n");

    // Simulating speed test for Romeo
    printf("Testing the speed for Romeo...\n");
    sleep(1); // Simulate delay
    romeo.download_speed = simulate_speed_test();
    romeo.upload_speed = simulate_speed_test();
    printf("Alas, the test is complete!\n\n");

    // Simulating speed test for Juliet
    printf("Now, testing the speed for Juliet...\n");
    sleep(1); // Simulate delay
    juliet.download_speed = simulate_speed_test();
    juliet.upload_speed = simulate_speed_test();
    printf("Alas, the test is complete!\n\n");

    // Display the results
    display_speed_test_results(&romeo);
    printf("\n");
    display_speed_test_results(&juliet);
    printf("\n");

    // A final declaration of love amidst data
    printf("For in this digital realm, our hearts race like the swiftest packets!\n");
    printf("Though the world may divide us, our connection shall remain ever strong.\n");

    return 0;
}