//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <microhttpd.h>
#include <unistd.h>

#define PORT 8888

struct connection_info_struct {
    int connection_type; 
    char *page; 
};

static int answer_to_connection(void *cls, struct MHD_Connection *connection, 
                                 const char *url, const char *method, 
                                 const char *version, const char *upload_data, 
                                 size_t *upload_data_size, void **con_cls) {
    struct connection_info_struct *connection_info;

    if (strcmp(method, "GET") != 0) 
        return MHD_NO; // Only accept GET requests

    connection_info = malloc(sizeof(struct connection_info_struct));
    connection_info->page = strdup(url);
    connection_info->connection_type = 0; 

    const char *response_str = "<html><body>Hello from C Browser Plugin!</body></html>";

    struct MHD_Response *response;
    response = MHD_create_response_from_buffer(strlen(response_str), 
                                               (void*)response_str, 
                                               MHD_RESPMEM_MUST_COPY); 
    int ret = MHD_queue_response(connection, MHD_HTTP_OK, response);
    MHD_destroy_response(response);
    free(connection_info->page);
    free(connection_info);
    return ret;
}

static void run_server() {
    struct MHD_Daemon *daemon;

    daemon = MHD_start_daemon(MHD_USE_SELECT_INTERNALLY, 
                               PORT, NULL, NULL, 
                               &answer_to_connection, NULL, 
                               MHD_OPTION_END);
    if (daemon == NULL) {
        fprintf(stderr, "Failed to start HTTP server\n");
        return;
    }

    printf("Server running on port %d. Press Enter to stop.\n", PORT);
    getchar(); // Wait for user input to stop the server

    MHD_stop_daemon(daemon);
    printf("Server stopped.\n");
}

int main(void) {
    run_server();
    return 0;
}