//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATA 100
#define MAX_STRING_LEN 50

typedef struct {
    char name[MAX_STRING_LEN];
    int age;
    float score;
} Person;

// Function to generate random persons to mine data from
void generate_people(Person *people, int n) {
    const char *names[] = {"Alice", "Bob", "Charlie", "Daisy", "Eve", "Frank", "Grace", "Hank", "Ivy", "Jack"};
    srand(time(NULL)); // Random seed based on current time

    for (int i = 0; i < n; i++) {
        strcpy(people[i].name, names[rand() % 10]);
        people[i].age = rand() % 30 + 20; // ages between 20 and 49
        people[i].score = (float)(rand() % 1000) / 10; // scores between 0.0 and 99.9
    }
}

// Function to display people who scored above a certain threshold
void display_high_scores(Person *people, int n, float threshold) {
    printf("\n*** The High Scorers Club ***\n");
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (people[i].score > threshold) {
            printf("Name: %s | Age: %d | Score: %.1f\n", people[i].name, people[i].age, people[i].score);
            count++;
        }
    }
    if (count == 0) {
        printf("No one made it to the club. Maybe they should try eating more salad? 🥗\n");
    } else {
        printf("Congratulations to our high scorers! 🎉\n");
    }
}

// Function to find the youngest person
void find_youngest(Person *people, int n) {
    int youngest_age = 100; // Arbitrary large age to start with
    char youngest_name[MAX_STRING_LEN] = "";

    for (int i = 0; i < n; i++) {
        if (people[i].age < youngest_age) {
            youngest_age = people[i].age;
            strcpy(youngest_name, people[i].name);
        }
    }
    printf("\nThe youngest person is %s with age %d. They should still be in school! 📚\n", youngest_name, youngest_age);
}

// Function to calculate the average score
float calculate_average_score(Person *people, int n) {
    float total_score = 0.0;
    
    for (int i = 0; i < n; i++) {
        total_score += people[i].score;
    }
    
    return total_score / n;
}

int main() {
    Person people[MAX_DATA];
    int num_people = 10;

    generate_people(people, num_people);
    
    printf("Welcome to the Silly Data Mining Adventure! 😄\n");
    
    float high_score_threshold = 70.0;
    display_high_scores(people, num_people, high_score_threshold);
    
    find_youngest(people, num_people);
    
    float average_score = calculate_average_score(people, num_people);
    printf("\nThe average score of these fine folks is %.2f. Not bad! 🍦\n", average_score);
    
    if (average_score > 75.0) {
        printf("Looks like they know their stuff! Time to throw a party! 🎊\n");
    } else {
        printf("Hmm, looks like they need a bit more practice! How about a fun quiz? 🤔\n");
    }

    printf("\nThank you for joining this absurd adventure in data mining. Goodbye! 👋\n");
    
    return 0;
}