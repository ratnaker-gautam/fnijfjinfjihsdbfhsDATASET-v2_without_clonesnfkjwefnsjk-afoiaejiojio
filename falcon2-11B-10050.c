//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Room {
    char* name;
    char* description;
    int minX;
    int maxX;
    int minY;
    int maxY;
    int minZ;
    int maxZ;
    int depth;
    int width;
    int height;
    int x;
    int y;
    int z;
    char* door;
};

struct Player {
    char* name;
    char* description;
    int health;
    int strength;
    int intelligence;
    int x;
    int y;
    int z;
    char* weapon;
    char* armor;
};

struct Haunt {
    char* name;
    char* description;
    int minX;
    int maxX;
    int minY;
    int maxY;
    int minZ;
    int maxZ;
    int depth;
    int width;
    int height;
    int x;
    int y;
    int z;
    char* door;
};

struct House {
    char* name;
    struct Room rooms[50];
    struct Player players[50];
    struct Haunt haunts[50];
    int numRooms;
    int numPlayers;
    int numHaunts;
};

int main() {
    srand(time(NULL));
    
    struct House myHouse;
    myHouse.name = "Spooky Mansion";
    
    struct Room room1;
    room1.name = "Living Room";
    room1.description = "A cozy living room filled with antique furniture and a roaring fireplace.";
    room1.minX = 0;
    room1.maxX = 10;
    room1.minY = 0;
    room1.maxY = 10;
    room1.minZ = 0;
    room1.maxZ = 10;
    room1.depth = 10;
    room1.width = 20;
    room1.height = 20;
    room1.x = 5;
    room1.y = 5;
    room1.z = 5;
    room1.door = "A large, ornate door";
    
    struct Room room2;
    room2.name = "Kitchen";
    room2.description = "A well-equipped kitchen with an old-fashioned stove and a large, wooden table.";
    room2.minX = 0;
    room2.maxX = 10;
    room2.minY = 0;
    room2.maxY = 10;
    room2.minZ = 0;
    room2.maxZ = 10;
    room2.depth = 10;
    room2.width = 20;
    room2.height = 20;
    room2.x = 10;
    room2.y = 5;
    room2.z = 5;
    room2.door = "A small, wooden door";
    
    struct Room room3;
    room3.name = "Bedroom";
    room3.description = "A dimly-lit bedroom with an antique four-poster bed and a large, dusty wardrobe.";
    room3.minX = 0;
    room3.maxX = 10;
    room3.minY = 0;
    room3.maxY = 10;
    room3.minZ = 0;
    room3.maxZ = 10;
    room3.depth = 10;
    room3.width = 20;
    room3.height = 20;
    room3.x = 15;
    room3.y = 5;
    room3.z = 5;
    room3.door = "A small, wooden door";
    
    struct Room room4;
    room4.name = "Attic";
    room4.description = "An eerie attic filled with old, dusty furniture and cobwebs.";
    room4.minX = 0;
    room4.maxX = 10;
    room4.minY = 0;
    room4.maxY = 10;
    room4.minZ = 0;
    room4.maxZ = 10;
    room4.depth = 10;
    room4.width = 20;
    room4.height = 20;
    room4.x = 20;
    room4.y = 5;
    room4.z = 5;
    room4.door = "A small, wooden door";
    
    struct Room room5;
    room5.name = "Basement";
    room5.description = "A dark and damp basement with old, rusty machinery and cobwebs.";
    room5.minX = 0;
    room5.maxX = 10;
    room5.minY = 0;
    room5.maxY = 10;
    room5.minZ = 0;
    room5.maxZ = 10;
    room5.depth = 10;
    room5.width = 20;
    room5.height = 20;
    room5.x = 25;
    room5.y = 5;
    room5.z = 5;
    room5.door = "A small, wooden door";
    
    myHouse.rooms[0] = room1;
    myHouse.rooms[1] = room2;
    myHouse.rooms[2] = room3;
    myHouse.rooms[3] = room4;
    myHouse.rooms[4] = room5;
    
    struct Player player1;
    player1.name = "John";
    player1.description = "A brave explorer with a sword and shield";
    player1.health = 100;
    player1.strength = 50;
    player1.intelligence = 40;
    player1.x = 10;
    player1.y = 10;
    player1.z = 10;
    player1.weapon = "Sword";
    player1.armor = "Chainmail";
    
    struct Player player2;
    player2.name = "Jane";
    player2.description = "A timid adventurer with a bow and arrows";
    player2.health = 80;
    player2.strength = 30;
    player2.intelligence = 60;
    player2.x = 20;
    player2.y = 20;
    player2.z = 20;
    player2.weapon = "Bow";
    player2.armor = "Leather";
    
    struct Haunt haunt1;
    haunt1.name = "Ghoul";
    haunt1.description = "A grotesque, rotting ghoul with glowing red eyes";
    haunt1.minX = 5;
    haunt1.maxX = 15;
    haunt1.minY = 5;
    haunt1.maxY = 15;
    haunt1.minZ = 5;
    haunt1.maxZ = 15;
    haunt1.depth = 10;
    haunt1.width = 20;
    haunt1.height = 20;
    haunt1.x = 10;
    haunt1.y = 10;
    haunt1.z = 10;
    haunt1.door = "A small, wooden door";
    
    struct Haunt haunt2;
    haunt2.name = "Witch";
    haunt2.description = "A malevolent witch with a cackling laugh";
    haunt2.minX = 15;
    haunt2.maxX = 25;
    haunt2.minY = 15;
    haunt2.maxY = 25;
    haunt2.minZ = 15;
    haunt2.maxZ = 25;
    haunt2.depth = 10;
    haunt2.width = 20;
    haunt2.height = 20;
    haunt2.x = 20;
    haunt2.y = 20;
    haunt2.z = 20;
    haunt2.door = "A small, wooden door";
    
    struct Haunt haunt3;
    haunt3.name = "Skeleton";
    haunt3.description = "A bony, skeletal warrior with a rusty sword";
    haunt3.minX = 25;
    haunt3.maxX = 35;
    haunt3.minY = 25;
    haunt3.maxY = 35;
    haunt3.minZ = 25;
    haunt3.maxZ = 35;
    haunt3.depth = 10;
    haunt3.width = 20;
    haunt3.height = 20;
    haunt3.x = 30;
    haunt3.y = 30;
    haunt3.z = 30;
    haunt3.door = "A small, wooden door";
    
    myHouse.players[0] = player1;
    myHouse.players[1] = player2;
    myHouse.haunts[0] = haunt1;
    myHouse.haunts[1] = haunt2;
    myHouse.haunts[2] = haunt3;
    
    printf("Welcome to the %s Haunted House Simulator!\n", myHouse.name);
    
    return 0;
}