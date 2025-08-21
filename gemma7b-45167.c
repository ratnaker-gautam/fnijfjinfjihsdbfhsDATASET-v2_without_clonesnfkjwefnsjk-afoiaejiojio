//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a haunted house
    int house_num = rand() % 10000;
    char house_addr[10] = "123 Main St., ";
    house_addr[9] = '\0';

    // Create a ghostly resident
    int resident_id = rand() % 100;
    char resident_name[20] = "Mr. Bartholomew";
    resident_name[19] = '\0';

    // Set the haunted house's atmosphere
    int mood = rand() % 3;
    switch (mood)
    {
        case 0:
            printf("The house stands silent, shrouded in an unsettling quiet.\n");
            break;
        case 1:
            printf("A chilling breeze whispers secrets through the decaying facade.\n");
            break;
        case 2:
            printf("The scent of decay and despair permeates the air.\n");
            break;
    }

    // Simulate ghostly activity
    int activity = rand() % 5;
    switch (activity)
    {
        case 0:
            printf("A cold wind whips through the halls, carrying the scent of roses.\n");
            break;
        case 1:
            printf("The lights flicker and dim, casting eerie shadows on the walls.\n");
            break;
        case 2:
            printf("A ghostly voice echoes through the house, whispering secrets.\n");
            break;
        case 3:
            printf("The hairs on your arms stand on end as a cold hand brushes against you.\n");
            break;
        case 4:
            printf("The smell of burning incense fills the air, but the scent fades as you move through the house.\n");
            break;
    }

    // Conclusion
    printf("You have visited the haunted house of %s at %s.\n", resident_name, house_addr);
    printf("Thank you for your time. Please leave the premises promptly.\n");

    return 0;
}