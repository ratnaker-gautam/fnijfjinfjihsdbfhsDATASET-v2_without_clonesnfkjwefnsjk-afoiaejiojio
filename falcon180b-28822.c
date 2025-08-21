//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print a random medieval-style insult
void insult() {
    const char* insults[] = {
        "Thou art a cowardly knave!",
        "Thy mother was a hamster and thy father smelt of elderberries!",
        "I fart in thy general direction!",
        "Thou hast the brain of a peahen!",
        "Thy wit is as sharp as a butter knife!"
    };
    
    int rand_insult = rand() % 5;
    printf("%s\n", insults[rand_insult]);
}

// Function to generate a random direction
char get_random_direction() {
    const char directions[] = {'N', 'S', 'E', 'W'};
    return directions[rand() % 4];
}

// Function to move the robot in a given direction
void move_robot(char direction) {
    if (direction == 'N') {
        printf("The robot trudges northward, through muck and mire.\n");
    } else if (direction == 'S') {
        printf("The robot journeys southward, seeking adventure.\n");
    } else if (direction == 'E') {
        printf("The robot ventures eastward, into the unknown.\n");
    } else if (direction == 'W') {
        printf("The robot wanders westward, towards the setting sun.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    int num_moves = rand() % 10 + 1; // Generate a random number of moves between 1 and 10
    
    for (int i = 0; i < num_moves; i++) {
        insult(); // Insult the player
        
        char direction = get_random_direction(); // Generate a random direction
        move_robot(direction); // Move the robot in that direction
        
        if (i == num_moves - 1) {
            printf("After many trials and tribulations, the robot finally reaches its destination.\n");
        }
    }
    
    return 0;
}