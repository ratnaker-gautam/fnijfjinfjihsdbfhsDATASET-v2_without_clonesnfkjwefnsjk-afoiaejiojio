//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_NUM_THREADS 10

// Fortune message structure
struct fortune_msg {
    char msg[100];
};

// Function to print fortune message
void *print_fortune(void *arg) {
    struct fortune_msg *msg = (struct fortune_msg *) arg;
    printf("%s\n", msg->msg);
    return NULL;
}

// Function to generate random fortune message
void generate_fortune(struct fortune_msg *msg) {
    char *fortunes[] = {
        "You will find great success in your endeavors.",
        "A pleasant surprise awaits you today.",
        "Your hard work will soon pay off.",
        "You will receive good news from a loved one.",
        "A new opportunity will present itself to you.",
        "You will overcome a challenge that has been troubling you.",
        "Your creativity will be praised by others.",
        "You will have a lucky day today.",
        "Someone will show you unexpected kindness.",
        "You will find inspiration in unexpected places."
    };

    srand(time(NULL));
    int rand_index = rand() % 10;
    strcpy(msg->msg, fortunes[rand_index]);
}

// Main function
int main() {
    pthread_t threads[MAX_NUM_THREADS];
    struct fortune_msg msg[MAX_NUM_THREADS];

    // Generate random fortune messages
    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        generate_fortune(&msg[i]);
    }

    // Create threads to print fortune messages
    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, print_fortune, &msg[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}