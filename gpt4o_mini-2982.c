//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATS 5
#define MAX_DOGS 5
#define MAX_ADOPTED 5

typedef struct Cat {
    char name[30];
    int age;
} Cat;

typedef struct Dog {
    char name[30];
    int age;
} Dog;

typedef struct Shelter {
    Cat cats[MAX_CATS];
    Dog dogs[MAX_DOGS];
    int cat_count;
    int dog_count;
    int adopted_cats[MAX_ADOPTED];
    int adopted_dogs[MAX_ADOPTED];
} Shelter;

void add_cat(Shelter *shelter, char *name, int age) {
    if (shelter->cat_count < MAX_CATS) {
        strcpy(shelter->cats[shelter->cat_count].name, name);
        shelter->cats[shelter->cat_count].age = age;
        shelter->cat_count++;
        printf("A new cat named %s has entered the sanctuary! Age: %d\n", name, age);
    } else {
        printf("Oh no! We can’t handle more cats! %s needs a temporary home!\n", name);
    }
}

void add_dog(Shelter *shelter, char *name, int age) {
    if (shelter->dog_count < MAX_DOGS) {
        strcpy(shelter->dogs[shelter->dog_count].name, name);
        shelter->dogs[shelter->dog_count].age = age;
        shelter->dog_count++;
        printf("A new dog named %s has woofed its way into the shelter! Age: %d\n", name, age);
    } else {
        printf("Oh no! We can’t adopt out more dogs! %s should consider a doggy Airbnb!\n", name);
    }
}

void adopt_cat(Shelter *shelter, int cat_index) {
    if (cat_index < shelter->cat_count) {
        shelter->adopted_cats[cat_index] = cat_index;
        printf("%s has been adopted! Happy trails!\n", shelter->cats[cat_index].name);
        shelter->cat_count--;
        for (int i = cat_index; i < shelter->cat_count; i++) {
            shelter->cats[i] = shelter->cats[i + 1];
        }
    } else {
        printf("Area of confusion! That cat index doesn’t exist!\n");
    }
}

void adopt_dog(Shelter *shelter, int dog_index) {
    if (dog_index < shelter->dog_count) {
        shelter->adopted_dogs[dog_index] = dog_index;
        printf("%s has been adopted! Woof and away!\n", shelter->dogs[dog_index].name);
        shelter->dog_count--;
        for (int i = dog_index; i < shelter->dog_count; i++) {
            shelter->dogs[i] = shelter->dogs[i + 1];
        }
    } else {
        printf("Area of confusion! That dog index doesn’t exist!\n");
    }
}

void list_animals(Shelter *shelter) {
    printf("\nCurrent Rescue Shelter Status:\n");
    printf("Available Cats:\n");
    for (int i = 0; i < shelter->cat_count; i++) {
        printf("Cat %d: %s, Age: %d\n", i + 1, shelter->cats[i].name, shelter->cats[i].age);
    }

    printf("\nAvailable Dogs:\n");
    for (int i = 0; i < shelter->dog_count; i++) {
        printf("Dog %d: %s, Age: %d\n", i + 1, shelter->dogs[i].name, shelter->dogs[i].age);
    }
}

int main() {
    Shelter shelter = { .cat_count = 0, .dog_count = 0 };

    // Let's add some kitties and puppies
    add_cat(&shelter, "Whiskers", 2);
    add_cat(&shelter, "Purrcy", 3);
    add_cat(&shelter, "Fuzzy", 1);
    add_cat(&shelter, "Meowzart", 4);
    add_cat(&shelter, "Catniss Everclean", 1);

    add_dog(&shelter, "Bark Twain", 3);
    add_dog(&shelter, "Dogzilla", 5);
    add_dog(&shelter, "Woofgang Amadeus", 4);
    add_dog(&shelter, "Marc Pawson", 6);
    add_dog(&shelter, "Chewbacca", 7);

    // Woah, too many animals!
    add_cat(&shelter, "Pawtrick", 2);
    add_dog(&shelter, "Scooby Doo", 5);
    
    // Let's list current animals
    list_animals(&shelter);

    // Adopting some fuzzy friends
    adopt_cat(&shelter, 2);
    adopt_dog(&shelter, 1);

    // Let's check the updated status of the shelter
    list_animals(&shelter);

    return 0;
}