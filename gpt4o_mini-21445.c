//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define NUM_WARRIORS 3
#define NUM_MAGES 2
#define NUM_MERCHANTS 2
#define RESOURCE_LIMIT 10

sem_t resourceSemaphore;

int sharedResources = 0;

void* warrior(void* id) {
    int warriorId = *(int*)id;
    while (1) {
        sleep(rand() % 3 + 1);  // Warrior takes time to gather resources
        printf("Warrior %d is ready to trade.\n", warriorId);

        // Warrier attempts to gather resources
        sem_wait(&resourceSemaphore);
        if (sharedResources < RESOURCE_LIMIT) {
            sharedResources++;
            printf("Warrior %d collected a resource. Total resources: %d\n", warriorId, sharedResources);
        }
        sem_post(&resourceSemaphore);
    }
    return NULL;
}

void* mage(void* id) {
    int mageId = *(int*)id;
    while (1) {
        sleep(rand() % 4 + 1);  // Mage takes time to prepare spells
        printf("Mage %d wants to summon magic!\n", mageId);

        // Mage attempts to gather resources
        sem_wait(&resourceSemaphore);
        if (sharedResources > 0) {
            sharedResources--;
            printf("Mage %d cast a spell using a resource. Total resources left: %d\n", mageId, sharedResources);
        }
        sem_post(&resourceSemaphore);
    }
    return NULL;
}

void* merchant(void* id) {
    int merchantId = *(int*)id;
    while (1) {
        sleep(rand() % 5 + 1);  // Merchant takes time to trade
        printf("Merchant %d is looking for customers!\n", merchantId);

        // Merchant attempts to trade
        sem_wait(&resourceSemaphore);
        if (sharedResources > 0) {
            sharedResources--;
            printf("Merchant %d traded a resource! Total remaining resources: %d\n", merchantId, sharedResources);
        } else {
            printf("Merchant %d found no resources left to trade!\n", merchantId);
        }
        sem_post(&resourceSemaphore);
    }
    return NULL;
}

int main() {
    pthread_t warriors[NUM_WARRIORS], mages[NUM_MAGES], merchants[NUM_MERCHANTS];
    int warriorIds[NUM_WARRIORS], mageIds[NUM_MAGES], merchantIds[NUM_MERCHANTS];

    // Initialize semaphore
    sem_init(&resourceSemaphore, 0, 1);

    // Create Warrior threads
    for (int i = 0; i < NUM_WARRIORS; i++) {
        warriorIds[i] = i + 1;
        pthread_create(&warriors[i], NULL, warrior, &warriorIds[i]);
    }

    // Create Mage threads
    for (int i = 0; i < NUM_MAGES; i++) {
        mageIds[i] = i + 1;
        pthread_create(&mages[i], NULL, mage, &mageIds[i]);
    }

    // Create Merchant threads
    for (int i = 0; i < NUM_MERCHANTS; i++) {
        merchantIds[i] = i + 1;
        pthread_create(&merchants[i], NULL, merchant, &merchantIds[i]);
    }

    // Join threads (though in this case, they'll run indefinitely)
    for (int i = 0; i < NUM_WARRIORS; i++) {
        pthread_join(warriors[i], NULL);
    }
    for (int i = 0; i < NUM_MAGES; i++) {
        pthread_join(mages[i], NULL);
    }
    for (int i = 0; i < NUM_MERCHANTS; i++) {
        pthread_join(merchants[i], NULL);
    }

    // Destroy semaphore
    sem_destroy(&resourceSemaphore);

    return 0;
}