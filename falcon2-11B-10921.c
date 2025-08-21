//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_TAGS 100

int main()
{
    srand(time(NULL)); // initialize random number generator
    int numBags = rand() % MAX_BAGS; // generate a random number of bags
    int numTags = rand() % MAX_TAGS; // generate a random number of tags

    // initialize bags and tags arrays
    int bags[MAX_BAGS];
    int tags[MAX_TAGS];

    // generate bag and tag IDs
    for (int i = 0; i < numBags; i++)
    {
        bags[i] = rand() % 1000; // generate a random bag ID
    }

    for (int i = 0; i < numTags; i++)
    {
        tags[i] = rand() % 1000; // generate a random tag ID
    }

    // simulate bag and tag assignment
    int bagCount = 0;
    int tagCount = 0;
    int bagIndex = 0;
    int tagIndex = 0;

    while (bagCount < numBags && tagCount < numTags)
    {
        int bag = bags[bagIndex];
        int tag = tags[tagIndex];

        // check if bag and tag are compatible
        if (bag == tag)
        {
            printf("Bag %d assigned to tag %d\n", bag, tag);
            bagCount++;
            tagCount--;
        }

        // advance indices
        bagIndex = (bagIndex + 1) % numBags;
        tagIndex = (tagIndex + 1) % numTags;
    }

    printf("Total bags: %d\n", numBags);
    printf("Total tags: %d\n", numTags);
    printf("Bags assigned: %d\n", bagCount);
    printf("Tags assigned: %d\n", tagCount);

    return 0;
}