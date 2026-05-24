#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {

    int sockfd;

    struct sockaddr_in server_addr;

    char message[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Socket creation failed\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8084);

    inet_pton(AF_INET,
              "127.0.0.1",
              &server_addr.sin_addr);

    connect(sockfd,
            (struct sockaddr *)&server_addr,
            sizeof(server_addr));

    printf("Enter Name and Roll Number: ");

    fgets(message, sizeof(message), stdin);

    send(sockfd,
         message,
         strlen(message),
         0);

    close(sockfd);

    return 0;
}
