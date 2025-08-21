//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: medieval
#include <stdio.h>
#include <SDL2/SDL.h>

#define SAMPLE_RATE 44100
#define AMPLITUDE 28000
#define DURATION 5 // Duration of audio in seconds

// A bard's chant in the language of the digital realm
void play_chant(Uint16 *buffer, int length) {
    for (int i = 0; i < length; ++i) {
        // Generate a simple sine wave for the bard's melody
        buffer[i] = (Sint16)(AMPLITUDE * SDL_sin(2.0 * M_PI * (440.0 / SAMPLE_RATE) * i));
    }
}

// The quest begins with the brave adventurer
int main(int argc, char *argv[]) {
    // Welcome to the kingdom of audio!
    printf("Hark! Welcome to the Kingdom of Audio Processing!\n");
    printf("Prepare for a melodious journey through the realm!\n");

    // Behold the creation of our audio buffer
    int total_samples = SAMPLE_RATE * DURATION;
    Uint16 *buffer = (Uint16 *)SDL_calloc(total_samples, sizeof(Uint16));
    if (!buffer) {
        fprintf(stderr, "Alas! Memory allocation failed!\n");
        return -1;
    }

    // Summon the SDL Wizardry
    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        fprintf(stderr, "Alas! SDL could not be summoned! Error: %s\n", SDL_GetError());
        SDL_free(buffer);
        return -1;
    }

    // The bard's melody, crafted from the essence of sound
    SDL_AudioSpec audio_spec;
    audio_spec.freq = SAMPLE_RATE;
    audio_spec.format = AUDIO_S16SYS;
    audio_spec.channels = 1; // Mono
    audio_spec.samples = 4096; // Buffer size
    audio_spec.callback = NULL; // No callback needed for this tale
    audio_spec.userdata = NULL; // No data for the bard...

    // We shall open the audio device for our signature tune!
    if (SDL_OpenAudio(&audio_spec, NULL) < 0) {
        fprintf(stderr, "Alas! Could not open audio device! Error: %s\n", SDL_GetError());
        SDL_free(buffer);
        SDL_Quit();
        return -1;
    }

    // The bard prepares to sing!
    play_chant(buffer, total_samples);

    // Let the melody resonate through the lands!
    SDL_PauseAudio(0); // Begin the performance

    // As the music plays, hold our steed for a while
    SDL_Delay(DURATION * 1000);

    // The concert comes to an end, and silence returns to the kingdom
    SDL_PauseAudio(1); // Stop the performance
    SDL_CloseAudio();

    // Free the memory and conclude the tale
    SDL_free(buffer);
    SDL_Quit();
    
    printf("The bard has finished the performance!\n");
    printf("May the echoes of this melody linger in your heart! Farewell!\n");
    
    return 0; // The quest is complete
}