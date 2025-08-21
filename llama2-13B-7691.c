//LLAMA2-13B DATASET v1.0 Category: Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct for a "relaxed" person
struct relaxed_person {
    char name[20];
    int age;
    float mood;
};

// Function to generate a random relaxed mood
float generate_mood() {
    return (float)(rand() % 100) / 100.0;
}

int main() {
    // Create a relaxed person
    struct relaxed_person person = {
        "Alice", 30, generate_mood()
    };

    // Print the person's information
    printf("Name: %s\nAge: %d\nMood: %f\n", person.name, person.age, person.mood);

    // Increase the person's age by 1 year
    person.age++;

    // Print the person's updated information
    printf("Name: %s\nAge: %d\nMood: %f\n", person.name, person.age, person.mood);

    // Take a nap and dream about a unicorn
    sleep(5);
    printf("Woke up from a nice nap and dreamt of a unicorn!\n");

    // Generate a random relaxed activity
    int activity = rand() % 5;
    switch (activity) {
        case 0:
            printf("Relaxing with a good book...\n");
            break;
        case 1:
            printf("Listening to soothing music...\n");
            break;
        case 2:
            printf("Watching a sunset...\n");
            break;
        case 3:
            printf("Taking a leisurely walk...\n");
            break;
        case 4:
            printf("Painting a landscape...\n");
            break;
    }

    return 0;
}