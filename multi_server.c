#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {

    int server_fd, client_fd;

    struct sockaddr_in server_addr, client_addr;

    socklen_t addr_size;

    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        printf("Socket creation failed\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8084);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd,
         (struct sockaddr *)&server_addr,
         sizeof(server_addr));

    listen(server_fd, 5);

    printf("Multi-client server waiting...\n");

    while (1) {

        addr_size = sizeof(client_addr);

        client_fd = accept(server_fd,
                           (struct sockaddr *)&client_addr,
                           &addr_size);

        if (fork() == 0) {

            close(server_fd);

            memset(buffer, 0, sizeof(buffer));

            recv(client_fd,
                 buffer,
                 sizeof(buffer),
                 0);

            printf("Client %s : %s\n",
                   inet_ntoa(client_addr.sin_addr),
                   buffer);

            close(client_fd);

            exit(0);
        }

        close(client_fd);
    }

    close(server_fd);

    return 0;
}
