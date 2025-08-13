#include <stdio.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT_NUMBER 8080


int main() {
    printf("Hello world from C\n");
    int server_fd;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT_NUMBER);

	int bindResult = bind(server_fd, (struct sockaddr *)&address, sizeof(address));

    if (bindResult < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    int addrlen = sizeof(address);

    printf("Socket created successfully. File descriptor: %d\n", server_fd);
    close(server_fd);

    return 0;
}
