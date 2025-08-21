//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: brave
#define PI 3.14159265358979323846
#define SAMPLE_RATE 1000.0
#define N 10

typedef struct {
    float data[N];
    int head;
    int tail;
} CircularBuffer;

CircularBuffer sine_wave_buffer, moving_average_buffer;
float sine_wave(float angle) {
    return sinf(angle);
}

void init_buffers() {
    sine_wave_buffer.head = 0;
    sine_wave_buffer.tail = 0;
    moving_average_buffer.head = 0;
    moving_average_buffer.tail = 0;
}

void circular_buffer_enqueue(CircularBuffer* buffer, float data) {
    buffer->data[buffer->head] = data;
    buffer->head = (buffer->head + 1) % N;
}

float circular_buffer_dequeue(CircularBuffer* buffer) {
    float data = buffer->data[buffer->tail];
    buffer->tail = (buffer->tail + 1) % N;
    return data;
}

float moving_average(CircularBuffer* buffer) {
    float sum = 0.0;
    for (int i = 0; i < N; i++) {
        sum += buffer->data[i];
    }
    return sum / N;
}

int main() {
    init_buffers();
    float time = 0.0;
    for (int i = 0; i < 10000; i++) {
        time += 1.0 / SAMPLE_RATE;
        float angle = 2.0 * PI * time;
        circular_buffer_enqueue(&sine_wave_buffer, sine_wave(angle));

        if (sine_wave_buffer.head == sine_wave_buffer.tail) {
            CircularBuffer temp_buffer;
            memcpy(&temp_buffer, &sine_wave_buffer, sizeof(CircularBuffer));
            circular_buffer_enqueue(&moving_average_buffer, moving_average(&sine_wave_buffer));
            memcpy(&sine_wave_buffer, &temp_buffer, sizeof(CircularBuffer));
        }

        if (moving_average_buffer.head == moving_average_buffer.tail) {
            printf("%.4f\n", moving_average(&moving_average_buffer));
            CircularBuffer temp_buffer;
            memcpy(&temp_buffer, &moving_average_buffer, sizeof(CircularBuffer));
            circular_buffer_enqueue(&moving_average_buffer, moving_average(&sine_wave_buffer));
            memcpy(&moving_average_buffer, &temp_buffer, sizeof(CircularBuffer));
        }
    }

    return 0;
}