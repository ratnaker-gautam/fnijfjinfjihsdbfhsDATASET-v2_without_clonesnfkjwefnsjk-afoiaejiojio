//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: futuristic
#include <stdio.h>
#include <time.h>

#define FUTURE_YEAR 2242

int main()
{
    time_t start_time, end_time;
    int words_per_minute, characters_per_second, speed_rating;
    char message[200];

    printf("Welcome to the Year %d Future Typing Speed Test!\n", FUTURE_YEAR);
    printf("Please enter a message below:\n");

    fgets(message, 200, stdin);

    start_time = time(NULL);
    printf("Typing... Please complete the following sentence:\n");
    printf("The quick brown fox jumps over the lazy dog.\n");

    fgets(message, 200, stdin);

    end_time = time(NULL);

    words_per_minute = (words_per_minute = words_per_minute_calc(message)) * 60;
    characters_per_second = characters_per_second_calc(message);
    speed_rating = speed_rating_calc(words_per_minute, characters_per_second);

    printf("Your typing speed is:\n");
    printf("Words per minute: %d\n", words_per_minute);
    printf("Characters per second: %d\n", characters_per_second);
    printf("Speed Rating: %d\n", speed_rating);

    return 0;
}

int words_per_minute_calc(char *message)
{
    int words = count_words(message);
    return words / 60;
}

int characters_per_second_calc(char *message)
{
    int characters = count_characters(message);
    return characters / 60;
}

int speed_rating_calc(int words_per_minute, int characters_per_second)
{
    int speed_rating = 0;
    if (words_per_minute >= 50)
    {
        speed_rating++;
    }
    if (characters_per_second >= 20)
    {
        speed_rating++;
    }
    return speed_rating;
}

int count_words(char *message)
{
    int words = 0;
    char *token = strtok(message, " ");
    while (token)
    {
        words++;
        token = strtok(NULL, " ");
    }
    return words;
}

int count_characters(char *message)
{
    int characters = 0;
    for (int i = 0; message[i] != '\0'; i++)
    {
        characters++;
    }
    return characters;
}