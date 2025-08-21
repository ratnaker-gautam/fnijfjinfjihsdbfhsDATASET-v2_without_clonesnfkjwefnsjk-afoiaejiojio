//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// A fair kingdom's secret: The SHA-like hash function
unsigned long long int secret_hash(const char* input) {
    unsigned long long int hash = 5381; 
    int ch;

    while ((ch = *input++)) {
        hash = ((hash << 5) + hash) + ch; // hash * 33 + ch
    }

    return hash;
}

// A valiant knight class, noble in purpose
typedef struct Knight {
    char name[50];
    unsigned long long int glory_score;
} Knight;

// The tale of knights and their glorious deeds
void recount_knight(Knight knight) {
    printf("In this illustrious hall, we recount the tale of Sir %s,\n", knight.name);
    printf("whose glory in battle shines like the brightest star,\n");
    printf("with a glory score of %llu!\n\n", knight.glory_score);
}

// The Royal Archive for storing heroic deeds
void store_knight_deeds(Knight* knights, int count) {
    printf("The Royal Archive now holds the following valiant knights:\n");
    for (int i = 0; i < count; i++) {
        recount_knight(knights[i]);
    }
}

// A quest for glory where knights reveal their hashes
void quest_for_glory(Knight* knights, int count) {
    printf("A quest unfolds in the kingdom as brave knights reveal their hashes:\n");
    
    for (int i = 0; i < count; i++) {
        knights[i].glory_score = secret_hash(knights[i].name);
        printf("Sir %s has a glorious hash of %llu!\n", knights[i].name, knights[i].glory_score);
    }
    
    printf("\nThe kingdom rejoices in the noble hashes!\n");
}

// A magical spell to commemorate the end of the knightly deeds
void farewell() {
    printf("As the moon rises over the castle walls,\n");
    printf("We bid farewell to the brave souls who ventured forth.\n");
    printf("May their tales be told for ages to come!\n");
}

int main() {
    // The gathering of valorous knights
    Knight knights[3] = {
        {"Lancelot", 0},
        {"Gawain", 0},
        {"Arthur", 0}
    };

    // Store the valiant deeds
    store_knight_deeds(knights, 3);

    // The quest for glory begins
    quest_for_glory(knights, 3);

    // A courteous farewell
    farewell();

    return 0;
}