//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <uv.h>

#define PORT 7000
#define BACKLOG 128
#define BUFFER_SIZE 1024

typedef struct {
    uv_tcp_t handle;
    uv_buf_t buffer;
} client_t;

void on_alloc(uv_handle_t* handle, size_t size, uv_buf_t* buf) {
    buf->base = (char*)malloc(size);
    buf->len = size;
}

void on_read(uv_stream_t* stream, ssize_t nread, const uv_buf_t* buf) {
    client_t* client = (client_t*)stream->data;

    if (nread > 0) {
        // Echo back the received data
        uv_buf_t echo_buf = uv_buf_init(buf->base, nread);
        uv_write_t* write_req = (uv_write_t*)malloc(sizeof(uv_write_t));
        uv_write(write_req, stream, &echo_buf, 1, NULL);
    } else {
        if (nread < 0) {
            if (nread == UV_EOF) {
                printf("Client disconnected.\n");
            } else {
                fprintf(stderr, "Read error %s\n", uv_strerror(nread));
            }
            uv_close((uv_handle_t*)stream, NULL);
        }
    }
    free(buf->base);
}

void on_connection(uv_stream_t* server, int status) {
    if (status < 0) {
        fprintf(stderr, "New connection error: %s\n", uv_strerror(status));
        return;
    }

    client_t* client = (client_t*)malloc(sizeof(client_t));
    client->buffer = uv_buf_init(NULL, 0);
    uv_tcp_init(uv_default_loop(), &client->handle);
    
    if (uv_accept(server, (uv_stream_t*)&client->handle) == 0) {
        client->handle.data = client; // Set client data for read callback
        uv_read_start((uv_stream_t*)&client->handle, on_alloc, on_read);
        printf("Client connected.\n");
    } else {
        uv_close((uv_handle_t*)&client->handle, NULL);
        free(client);
    }
}

int main() {
    uv_loop_t* loop = uv_default_loop();
    uv_tcp_t server;

    uv_tcp_init(loop, &server);
    
    struct sockaddr_in addr;
    uv_ip4_addr("0.0.0.0", PORT, &addr);

    uv_tcp_bind(&server, (const struct sockaddr*)&addr, 0);
    int r = uv_listen((uv_stream_t*)&server, BACKLOG, on_connection);
    if (r) {
        fprintf(stderr, "Listen error: %s\n", uv_strerror(r));
        return 1;
    }

    printf("Echo server is running on port %d\n", PORT);
    return uv_run(loop, UV_RUN_DEFAULT);
}