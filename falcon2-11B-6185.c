//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_STARSHIP_NAME_LENGTH 50
#define MAX_STARSHIP_LENGTH 1000
#define MAX_ROBOT_NAME_LENGTH 50
#define MAX_ROBOT_LENGTH 1000
#define MAX_PLANET_NAME_LENGTH 50
#define MAX_PLANET_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float weight;
    char occupation[MAX_NAME_LENGTH];
} Person;

typedef struct {
    char name[MAX_STARSHIP_NAME_LENGTH];
    int capacity;
    float speed;
} Starship;

typedef struct {
    char name[MAX_ROBOT_NAME_LENGTH];
    int intelligence;
    float accuracy;
} Robot;

typedef struct {
    char name[MAX_PLANET_NAME_LENGTH];
    int population;
    float gravity;
} Planet;

Person createPerson(const char* name, int age, float weight, const char* occupation) {
    Person person;
    strcpy(person.name, name);
    person.age = age;
    person.weight = weight;
    strcpy(person.occupation, occupation);
    return person;
}

Starship createStarship(const char* name, int capacity, float speed) {
    Starship starship;
    strcpy(starship.name, name);
    starship.capacity = capacity;
    starship.speed = speed;
    return starship;
}

Robot createRobot(const char* name, int intelligence, float accuracy) {
    Robot robot;
    strcpy(robot.name, name);
    robot.intelligence = intelligence;
    robot.accuracy = accuracy;
    return robot;
}

Planet createPlanet(const char* name, int population, float gravity) {
    Planet planet;
    strcpy(planet.name, name);
    planet.population = population;
    planet.gravity = gravity;
    return planet;
}

int main() {
    // Create some people
    Person person1 = createPerson("John Doe", 30, 70.5, "Astronaut");
    Person person2 = createPerson("Jane Smith", 25, 60.3, "Engineer");
    
    // Create some starships
    Starship starship1 = createStarship("Enterprise", 100, 0.8);
    Starship starship2 = createStarship("Voyager", 50, 0.9);
    
    // Create some robots
    Robot robot1 = createRobot("R2-D2", 8, 0.99);
    Robot robot2 = createRobot("Wall-E", 6, 0.98);
    
    // Create some planets
    Planet planet1 = createPlanet("Earth", 7500000000, 9.8);
    Planet planet2 = createPlanet("Mars", 2500000, 3.72);
    
    // Print the details of the created objects
    printf("Person 1:\n");
    printf("Name: %s\n", person1.name);
    printf("Age: %d\n", person1.age);
    printf("Weight: %.2f\n", person1.weight);
    printf("Occupation: %s\n\n", person1.occupation);
    
    printf("Starship 1:\n");
    printf("Name: %s\n", starship1.name);
    printf("Capacity: %d\n", starship1.capacity);
    printf("Speed: %.2f\n\n", starship1.speed);
    
    printf("Robot 1:\n");
    printf("Name: %s\n", robot1.name);
    printf("Intelligence: %d\n", robot1.intelligence);
    printf("Accuracy: %.2f\n\n", robot1.accuracy);
    
    printf("Planet 1:\n");
    printf("Name: %s\n", planet1.name);
    printf("Population: %d\n", planet1.population);
    printf("Gravity: %.2f\n", planet1.gravity);
    
    return 0;
}