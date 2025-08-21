//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Structure to store fortune data
typedef struct {
    char* description;
    int probability;
} Fortune;

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to get a random fortune from the list
Fortune* get_random_fortune(Fortune fortunes[], int num_fortunes) {
    int random_index = rand_range(0, num_fortunes - 1);
    return &fortunes[random_index];
}

// Initialize the random number generator
void init_rand() {
    srand(time(NULL));
}

// Function to print a fortune
void print_fortune(Fortune fortune) {
    printf("Your fortune:\n");
    printf("%s\n", fortune.description);
}

// Array of fortunes with their respective probabilities
Fortune fortunes[] = {
    {"The stars align in your favor today. Great opportunities await you.", 60},
    {"Prepare for a day of challenges and hard work. Persevere and you shall overcome.", 30},
    {"Today, focus on the small things and find joy in the simple pleasures.", 5},
    {"Your intuition will serve you well today. Trust yourself.", 10},
    {"Be cautious in your actions today. The outcome may not be what you expect.", 2},
    {"Good fortune favors the bold. Take risks and reap the rewards.", 5},
    {"Your creativity will shine today. Use it to your advantage.", 15},
    {"Your hard work and dedication will pay off in the long run.", 20},
    {"The universe conspires to bring you happiness and success.", 1},
    {"Your past actions have consequences. Learn from them and move forward.", 2}
};

int main() {
    init_rand(); // Initialize the random number generator

    // Get a random fortune from the list
    Fortune* fortune = get_random_fortune(fortunes, sizeof(fortunes) / sizeof(Fortune));

    // Print the fortune
    print_fortune(*fortune);

    return 0;
}