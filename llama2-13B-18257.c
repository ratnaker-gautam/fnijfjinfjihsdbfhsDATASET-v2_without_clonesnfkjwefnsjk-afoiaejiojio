//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: funny
// 🐰💩👀 Welcome to the greatest database simulation ever created! 💥👏

// We'll be using the finest data types known to mankind:
typedef struct {
    int num_bunnies;  // 🐰
    char* bunny_name; // "Flopsy", "Mopsy", or "Cottontail"
    float bunny_weight; // in pounds, of course! 🐰
} bunny_t;

typedef struct {
    int num_carrots; // 🥕
    char* carrot_name; // "Orange", "Red", or "Purple"
    float carrot_weight; // in ounces, naturally! 🥕
} carrot_t;

// Now let's create some bunnies and carrots! 🐰🥕
bunny_t bunnies[3] = {
    {3, "Flopsy", 2.5}, // 🐰
    {2, "Mopsy", 3.25}, // 🐰
    {1, "Cottontail", 4.5} // 🐰
};

carrot_t carrots[3] = {
    {5, "Orange", 1.5}, // 🥕
    {3, "Red", 2.25}, // 🥕
    {2, "Purple", 3.75} // 🥕
};

// 👀 Let's add some data to our database! 📈
void add_bunny(bunny_t* bunny) {
    printf("🐰 New bunny added: %s (%d, %f pounds)\n", bunny->bunny_name, bunny->num_bunnies, bunny->bunny_weight);
}

void add_carrot(carrot_t* carrot) {
    printf("🥕 New carrot added: %s (%d, %f ounces)\n", carrot->carrot_name, carrot->num_carrots, carrot->carrot_weight);
}

// 🤔 Now let's query our database! 💡
void get_bunny(int index) {
    printf("🐰 Bunny %d: %s (%d, %f pounds)\n", index, bunnies[index].bunny_name, bunnies[index].num_bunnies, bunnies[index].bunny_weight);
}

void get_carrot(int index) {
    printf("🥕 Carrot %d: %s (%d, %f ounces)\n", index, carrots[index].carrot_name, carrots[index].num_carrots, carrots[index].carrot_weight);
}

int main() {
    // 🐰 Let's add some bunnies and carrots!
    add_bunny(&bunnies[0]);
    add_bunny(&bunnies[1]);
    add_bunny(&bunnies[2]);

    add_carrot(&carrots[0]);
    add_carrot(&carrots[1]);
    add_carrot(&carrots[2]);

    // 👀 Now let's query our database!
    get_bunny(0);
    get_bunny(1);
    get_bunny(2);

    get_carrot(0);
    get_carrot(1);
    get_carrot(2);

    return 0;
}