//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50

// Struct to hold each data entry 
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float score;
} Entry;

// Function to generate random data
void generate_data(Entry entries[], int count) {
    const char *names[] = {"Alice", "Bob", "Charlie", "Diana", "Edward", "Fiona", "George", 
                           "Hannah", "Ian", "Julia", "Karl", "Luna"};
    int name_count = sizeof(names) / sizeof(names[0]);
    
    srand(time(NULL)); // Seed for random number generation
    
    for (int i = 0; i < count; i++) {
        strncpy(entries[i].name, names[rand() % name_count], MAX_NAME_LEN);
        entries[i].age = rand() % 50 + 20; // Ages between 20 and 69
        entries[i].score = (float)(rand() % 101); // Scores between 0 and 100
    }
}

// Function for simple data mining: Calculate average age and score
void calculate_averages(Entry entries[], int count, float *avg_age, float *avg_score) {
    float total_age = 0, total_score = 0;

    for (int i = 0; i < count; i++) {
        total_age += entries[i].age;
        total_score += entries[i].score;
    }
    
    *avg_age = total_age / count;
    *avg_score = total_score / count;
}

// Function to display the dataset
void display_data(Entry entries[], int count) {
    printf("\nData Entries:\n");
    printf("-------------------------------------------------\n");
    printf("| %-10s | %-3s | %-5s |\n", "Name", "Age", "Score");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-10s | %-3d | %-5.2f |\n", entries[i].name, entries[i].age, entries[i].score);
    }
    printf("-------------------------------------------------\n");
}

// Function to find highest scoring entry
void find_high_score(Entry entries[], int count) {
    Entry highest = entries[0]; // Initialize to the first entry
    
    for (int i = 1; i < count; i++) {
        if (entries[i].score > highest.score) {
            highest = entries[i];
        }
    }

    printf("Highest Scoring Entry:\n");
    printf("Name: %s, Age: %d, Score: %.2f\n", highest.name, highest.age, highest.score);
}

// The main function where magic happens
int main() {
    Entry entries[MAX_ENTRIES];
    int entry_count = 10; // Change this value for more entries
    float avg_age, avg_score;

    // Generate sample data
    generate_data(entries, entry_count);

    // Display the generated data
    display_data(entries, entry_count);

    // Calculate and display averages
    calculate_averages(entries, entry_count, &avg_age, &avg_score);
    printf("Average Age: %.2f\n", avg_age);
    printf("Average Score: %.2f\n", avg_score);

    // Find and display the highest scoring entry
    find_high_score(entries, entry_count);
    
    return 0;
}