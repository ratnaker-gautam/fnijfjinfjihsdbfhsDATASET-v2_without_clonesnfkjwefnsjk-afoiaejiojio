//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: ultraprecise
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

typedef enum Fortune {
    FORTUNE_LOVE,
    FORTUNE_WEALTH,
    FORTUNE_HEALTH,
    FORTUNE_WISDOM,
    FORTUNE_FAME,
    FORTUNE_CREATIVITY,
    FORTUNE_SPIRITUALITY,
    FORTUNE_SUCCESS,
    FORTUNE_HAPPINESS,
    FORTUNE_LONGEVITY
} Fortune;

typedef struct Prediction {
    Fortune fortune;
    char *description;
} Prediction;

Prediction predictions[] = {
    {FORTUNE_LOVE, "You will find true love in the most unexpected place."},
    {FORTUNE_WEALTH, "You will inherit a large sum of money."},
    {FORTUNE_HEALTH, "You will live a long and healthy life."},
    {FORTUNE_WISDOM, "You will gain valuable knowledge that will help you achieve your goals."},
    {FORTUNE_FAME, "You will become famous for your talents."},
    {FORTUNE_CREATIVITY, "You will have a brilliant idea that will change the world."},
    {FORTUNE_SPIRITUALITY, "You will have a spiritual awakening that will bring you peace and happiness."},
    {FORTUNE_SUCCESS, "You will achieve great success in all your endeavors."},
    {FORTUNE_HAPPINESS, "You will find happiness in the simplest things in life."},
    {FORTUNE_LONGEVITY, "You will live a long and happy life."}
};

void shuffle_predictions(Prediction *predictions, size_t size) {
    for (size_t i = 0; i < size; i++) {
        size_t j = rand() % size;
        Prediction temp = predictions[i];
        predictions[i] = predictions[j];
        predictions[j] = temp;
    }
}

Prediction get_prediction() {
    srand(time(NULL));
    shuffle_predictions(predictions, sizeof(predictions) / sizeof(Prediction));
    return predictions[0];
}

int main() {
    Prediction prediction = get_prediction();
    printf("Your fortune is: %s\n", prediction.description);
    return 0;
}