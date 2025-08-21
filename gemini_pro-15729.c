//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: real-life
#include <stdio.h>

int main() {
    // Define a struct to represent a recipe
    typedef struct {
        char name[50];
        int ingredients_count;
        char ingredients[100][50];
        int quantities[100];
        int steps_count;
        char steps[100][100];
    } Recipe;

    // Define a function to print a recipe
    void print_recipe(Recipe recipe) {
        printf("Name: %s\n", recipe.name);
        printf("Ingredients:\n");
        for (int i = 0; i < recipe.ingredients_count; i++) {
            printf("  - %s (%d)\n", recipe.ingredients[i], recipe.quantities[i]);
        }
        printf("Steps:\n");
        for (int i = 0; i < recipe.steps_count; i++) {
            printf("  - %s\n", recipe.steps[i]);
        }
    }

    // Define a function to calculate the total cost of a recipe
    double calculate_cost(Recipe recipe) {
        double total_cost = 0;
        for (int i = 0; i < recipe.ingredients_count; i++) {
            // Assume the cost of each ingredient is 1 dollar
            total_cost += recipe.quantities[i];
        }
        return total_cost;
    }

    // Define a function to find the most expensive ingredient in a recipe
    char* find_most_expensive_ingredient(Recipe recipe) {
        char* most_expensive_ingredient = NULL;
        double highest_cost = 0;
        for (int i = 0; i < recipe.ingredients_count; i++) {
            // Assume the cost of each ingredient is 1 dollar
            double cost = recipe.quantities[i];
            if (cost > highest_cost) {
                highest_cost = cost;
                most_expensive_ingredient = recipe.ingredients[i];
            }
        }
        return most_expensive_ingredient;
    }

    // Define a function to check if a recipe is vegan
    int is_vegan(Recipe recipe) {
        for (int i = 0; i < recipe.ingredients_count; i++) {
            // Check if the ingredient contains any animal products
            if (strstr(recipe.ingredients[i], "meat") != NULL || strstr(recipe.ingredients[i], "eggs") != NULL || strstr(recipe.ingredients[i], "dairy") != NULL) {
                return 0;
            }
        }
        return 1;
    }

    // Create a recipe for a simple pasta dish
    Recipe pasta = {
        "Pasta with tomato sauce",
        5,
        {"pasta", "tomatoes", "onions", "garlic", "olive oil"},
        {1, 2, 1, 2, 1},
        4,
        {"Boil the pasta", "Sauté the onions and garlic", "Add the tomatoes", "Simmer for 30 minutes", "Serve"}
    };

    // Print the recipe
    print_recipe(pasta);

    // Calculate the total cost of the recipe
    double total_cost = calculate_cost(pasta);
    printf("Total cost: %f\n", total_cost);

    // Find the most expensive ingredient in the recipe
    char* most_expensive_ingredient = find_most_expensive_ingredient(pasta);
    printf("Most expensive ingredient: %s\n", most_expensive_ingredient);

    // Check if the recipe is vegan
    int is_vegan_result = is_vegan(pasta);
    if (is_vegan_result) {
        printf("The recipe is vegan\n");
    } else {
        printf("The recipe is not vegan\n");
    }

    return 0;
}