//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  char *fortune;
  int weight;
} fortune_t;

fortune_t fortunes[] = {
  {"You will find happiness in the simplest of things.", 10},
  {"A new opportunity will come your way soon.", 10},
  {"You have a great deal of potential.", 10},
  {"Your dreams will come true if you believe in yourself.", 10},
  {"You are loved by many people.", 10},
  {"You are strong and capable.", 10},
  {"You are beautiful and unique.", 10},
  {"You are a good person.", 10},
  {"You will achieve great things in life.", 10},
  {"You are destined for greatness.", 10},
  {"You will find your soulmate soon.", 10},
  {"You will have a long and happy life.", 10},
  {"You will be successful in all that you do.", 10},
  {"You are a blessing to those around you.", 10},
  {"You are a light in the darkness.", 10},
  {"You are a force for good in the world.", 10},
  {"You are a beacon of hope for others.", 10},
  {"You are an inspiration to all who know you.", 10},
  {"You are a gift to the world.", 10},
  {"You are a treasure to be cherished.", 10},
  {"You are a miracle.", 10},
  {"You are a blessing from God.", 10},
  {"You are loved by the universe.", 10}
};

int main() {
  srand(time(NULL));

  int total_weight = 0;
  for (int i = 0; i < sizeof(fortunes) / sizeof(fortune_t); i++) {
    total_weight += fortunes[i].weight;
  }

  int random_number = rand() % total_weight;

  int current_weight = 0;
  for (int i = 0; i < sizeof(fortunes) / sizeof(fortune_t); i++) {
    current_weight += fortunes[i].weight;
    if (random_number < current_weight) {
      printf("%s\n", fortunes[i].fortune);
      break;
    }
  }

  return 0;
}