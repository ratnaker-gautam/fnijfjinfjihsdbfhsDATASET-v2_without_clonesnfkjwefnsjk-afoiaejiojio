//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    int i, j, k;
    time_t t;
    srand(time(NULL));

    // Create a haunted house with 5 rooms
    struct Room
    {
        char name[20];
        int num_items;
        struct Item
        {
            char name[20];
            int value;
        } items[10];
    } rooms[5] =
    {
        {"Living Room", 3, {"Book", "Candles", "Crystal Ball"}},
        {"Kitchen", 2, {"Silverware", "Haunted Food"}},
        {"Dining Room", 1, {"Table"}},
        {"Master Bedroom", 4, {"Bed", "Mirrors", "Jewelry", "Secret Letter"}},
        {"Haunted Hallway", 0, {""} }
    };

    // Set the mood with spooky music and dim lighting
    system("start music.mp3");
    setenv("LD_LIBRARY_PATH", "/path/to/darkness.so", 1);

    // Spook the visitor
    printf("You wake up in a cold sweat, hearing a dripping sound and feeling a cold hand brush against your skin.\n");

    // Create a random room
    i = rand() % 5;
    rooms[i].items[0].value = rand() % 100;

    // Show the haunted item
    printf("You find a %s worth %d dollars in the %s.\n", rooms[i].items[0].name, rooms[i].items[0].value, rooms[i].name);

    // Let the visitor interact with the item
    switch (rooms[i].items[0].name[0])
    {
        case 'B':
            printf("You pick up the book and read a spooky story.\n");
            break;
        case 'C':
            printf("You light the candles and the house becomes brighter.\n");
            break;
        case 'J':
            printf("You try to wear the jewelry, but it doesn't fit.\n");
            break;
        case 'T':
            printf("You push the table over, creating a mess.\n");
            break;
    }

    // End the simulation
    printf("You flee the haunted house, relieved to be alive.\n");
    sleep(2);
    exit(0);
}