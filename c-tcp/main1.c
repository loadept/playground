#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

int main() {
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Failed to open inet socket");
        return 1;
    }

    int opt = 1;
    setsockopt(sock_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    int b = bind(sock_fd, (struct sockaddr*)&address, sizeof(address));
    if (b < 0) {
        perror("Failed to bind socket");
        close(sock_fd);
        return 1;
    }

    int l = listen(sock_fd, 3);
    if (l < 0) {
        perror("Failed to listen connections");
        close(sock_fd);
        return 1;
    }

    printf("Papu's server listen on :8080\n");
    struct sockaddr_in cli_address;
    socklen_t addrlen;

    for(;;) {
        addrlen = sizeof(cli_address);

        int con_sock_fd = accept(sock_fd, (struct sockaddr*)&cli_address, &addrlen);
        if (con_sock_fd < 0) {
            perror("Failed to accept connection");
            continue;
        }

        char buff[1024] = {'\0'};
        int n = read(con_sock_fd, buff, sizeof(buff) - 1);
        if (n > 0) {
            buff[n] = '\0';
            printf("[client] %s\n", buff);
        }

        char str_response[] = "HTTP/1.1 200 OK\r\nContent-Length: 5\r\nContent-Type: text/plain\r\n\r\nhelo\n";

        write(con_sock_fd, str_response, strlen(str_response));
        close(con_sock_fd);
    }

    printf("Close main socket\n");
    close(sock_fd);
}
