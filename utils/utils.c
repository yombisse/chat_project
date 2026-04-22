#include "utils.h"

int create_socket(void)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        perror("socket error");
        exit(EXIT_FAILURE);
    }
    return sock;
}

int parse_port(const char *str)
{
    int port = atoi(str);

    if (port < 1 || port > 65535)
    {
        fprintf(stderr, "Port invalide: %s\n", str);
        return -1;
    }
    return port;
}

void init_addr(struct sockaddr_in *addr, const char *ip, int port)
{
    memset(addr, 0, sizeof(*addr));

    addr->sin_family = AF_INET;
    addr->sin_port = htons(port);

    if (ip)
        addr->sin_addr.s_addr = inet_addr(ip);
    else
        addr->sin_addr.s_addr = INADDR_ANY;
}

void set_reuse_addr(int sock)
{
    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
}

void clear_buffer(char *buf, size_t size)
{
    memset(buf, 0, size);
}

int safe_recv(int sock, char *buf, size_t len, int flags)
{
    int bytes = recv(sock, buf, len, flags);

    if (bytes <= 0)
        return -1;

    return bytes;
}

void close_socket(int sock)
{
    close(sock);
}

void safe_close(int *sock_ptr)
{
    if (sock_ptr && *sock_ptr != -1)
    {
        close_socket(*sock_ptr);
        *sock_ptr = -1;
    }
}