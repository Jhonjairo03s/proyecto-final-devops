#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in addr;
    int opt = 1;
    const char *response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 31\r\n"
        "Connection: close\r\n\r\n"
        "Servidor C POSIX operativo!\n";

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
        return (1);

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
        return (close(server_fd), 1);

    if (listen(server_fd, 10) < 0)
        return (close(server_fd), 1);

    while (1)
    {
        client_fd = accept(server_fd, NULL, NULL);
        if (client_fd >= 0)
        {
            write(client_fd, response, strlen(response));
            close(client_fd);
        }
    }
    close(server_fd);
    return (0);
}

