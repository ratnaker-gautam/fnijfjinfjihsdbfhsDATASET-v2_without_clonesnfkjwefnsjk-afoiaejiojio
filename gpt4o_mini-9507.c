//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void printLight(char *color) {
    printf("\n=====================\n");
    printf("      Traffic Light  \n");
    printf("=====================\n");

    if (strcmp(color, "RED") == 0) {
        printf("\n   [ * * * ]   \n");
        printf("     *  *  \n");
        printf("   [ R E D ]   \n");
    } else if (strcmp(color, "YELLOW") == 0) {
        printf("\n   [ * * * ]   \n");
        printf("        *      \n");
        printf("   [ Y E L L O W ]   \n");
    } else if (strcmp(color, "GREEN") == 0) {
        printf("\n   [ * * * ]   \n");
        printf("   *     *  \n");
        printf("   [ G R E E N ]   \n");
    }

    printf("=====================\n");
}

void trafficLightController() {
    char *lights[] = {"RED", "YELLOW", "GREEN"};
    int duration[] = {5, 2, 5};  // Duration for each light in seconds

    while (1) {
        for (int i = 0; i < 3; i++) {
            printLight(lights[i]);
            printf("Now the light is %s! Please wait for %d seconds...\n", lights[i], duration[i]);
            sleep(duration[i]); // Wait for the green light duration
        }
        printf("\nAll lights are done for this cycle! Let's go again!\n");
    }
}

int main() {
    printf("Welcome to the Joyful Traffic Light Simulator!\n");
    printf("====================================\n");
    printf("Get ready for a colorful ride!\n");
    printf("====================================\n");

    trafficLightController();

    return 0;
}