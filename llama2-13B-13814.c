//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define CPU_SAMPLING_RATE 1000
#define CPU_WAVE_MAX 100

struct waveform {
    int16_t data[CPU_WAVE_MAX];
    int16_t len;
};

void init_waveform(struct waveform *waveform) {
    memset(waveform, 0, sizeof(struct waveform));
    waveform->len = 0;
}

void add_sample(struct waveform *waveform, int sample) {
    if (waveform->len >= CPU_WAVE_MAX) {
        waveform->data[0] = sample;
        waveform->len = 1;
    } else {
        waveform->data[waveform->len] = sample;
        waveform->len++;
    }
}

void draw_waveform(struct waveform *waveform) {
    int i;
    for (i = 0; i < waveform->len; i++) {
        printf("%3d", waveform->data[i]);
    }
    printf("\n");
}

int main() {
    struct waveform waveform;
    init_waveform(&waveform);

    while (1) {
        int cpu_usage = get_cpu_usage();
        add_sample(&waveform, cpu_usage);
        draw_waveform(&waveform);
        usleep(CPU_SAMPLING_RATE * 1000);
    }

    return 0;
}

int get_cpu_usage() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    int usage = (ts.tv_sec * 100) + (ts.tv_nsec / 1000000);
    return usage;
}