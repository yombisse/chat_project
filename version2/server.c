#include "../utils/utils.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <unistd.h>

#define MAX_CLIENTS 20
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int port = parse_port(argv[1]);
    if (port == -1)
        exit(EXIT_FAILURE);

    int server_socket = create_socket();
    set_reuse_addr(server_socket);

    struct sockaddr_in server_addr;
    init_addr(&server_addr, NULL, port);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    printf("Server V2 started on port %d\n", port);

    int client_sockets[MAX_CLIENTS] = {0};

    fd_set readfds;

    while (1)
    {
        FD_ZERO(&readfds);
        FD_SET(server_socket, &readfds);

        int max_sd = server_socket;

        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            int sd = client_sockets[i];

            if (sd > 0)
                FD_SET(sd, &readfds);

            if (sd > max_sd)
                max_sd = sd;
        }

        select(max_sd + 1, &readfds, NULL, NULL, NULL);

        // NEW CONNECTION
        if (FD_ISSET(server_socket, &readfds))
        {
            int new_socket = accept(server_socket, NULL, NULL);

            printf("[NEW CLIENT] socket=%d\n", new_socket);

            int added = 0;

            for (int i = 0; i < MAX_CLIENTS; i++)
            {
                if (client_sockets[i] == 0)
                {
                    client_sockets[i] = new_socket;
                    added = 1;
                    break;
                }
            }

            if (!added)
            {
                printf("Server full (20 clients max)\n");
                close(new_socket);
            }
        }

        // CLIENT MESSAGE
        char buffer[BUFFER_SIZE];

        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            int sd = client_sockets[i];

            if (sd > 0 && FD_ISSET(sd, &readfds))
            {
                int valread = recv(sd, buffer, BUFFER_SIZE, 0);

                if (valread <= 0)
                {
                    printf("[CLIENT DISCONNECTED]\n");
                    close(sd);
                    client_sockets[i] = 0;
                }
                else
                {
                    buffer[valread] = '\0';

                    printf("[MSG] %s\n", buffer);

                    send(sd, buffer, valread, 0);
                }
            }
        }
    }

    close(server_socket);
    return 0;
}