//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

void display_intro() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two star-crossed lovers, Romeo and Juliet,\n");
    printf("They seek the truth of connection unseen,\n");
    printf("In the realm of bandwidth, where data flows yet.\n\n");
    printf("Alas! Their quest for speed doth commence,\n");
    printf("A digital dance, a measure of their fate,\n");
    printf("As packets race, in a joyous suspense,\n");
    printf("Their love grows stronger, as they iterate.\n\n");
}

double mock_download_speed() {
    double speed = (rand() % 1000 + 1) / 10.0; // Speed in Mbps
    return speed;
}

double mock_upload_speed() {
    double speed = (rand() % 500 + 1) / 10.0; // Speed in Mbps
    return speed;
}

void perform_speed_test() {
    srand(time(0)); // Seed the random number generator
    printf("Oh, noble friends, let us gauge their plight,\n");
    printf("The internet beckons, speed we shall find.\n");
    
    printf("Measuring download speed...\n");
    sleep(2); // Simulate time taken for the test
    double download_speed = mock_download_speed();
    printf("What light through yonder window breaks?\n");
    printf("Download speed: %.1f Mbps\n\n", download_speed);
    
    printf("Measuring upload speed...\n");
    sleep(2); // Simulate time taken for the test
    double upload_speed = mock_upload_speed();
    printf("Upload speed: %.1f Mbps\n", upload_speed);
    
    printf("In perfect harmony, their speeds align,\n");
    printf("Two lovers united by connection divine.\n");
}

void display_conclusion() {
    printf("Thus ends our tale, with speeds we do crown,\n");
    printf("Romeo and Juliet, forever renowned.\n");
    printf("For in the world of bandwidth, love is the key,\n");
    printf("As they surf the web with joyous glee.\n");
}

int main() {
    display_intro();
    perform_speed_test();
    display_conclusion();
    return 0;
}