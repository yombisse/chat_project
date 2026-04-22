#include "../utils/utils.h"
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port_number>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int port = parse_port(argv[1]);
    if (port == -1) {
        exit(EXIT_FAILURE);
    }

    int server_socket = -1;
    int client_socket = -1;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];

    server_socket = create_socket();
    set_reuse_addr(server_socket);

    printf("Socket serveur cree avec succes\n");

    init_addr(&server_addr, NULL, port);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Erreur bind");
        safe_close(&server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Bind reussi sur le port %d\n", port);

    if (listen(server_socket, 5) == -1) {
        perror("Erreur de listen (ecoute)");
        safe_close(&server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Serveur en ecoute sur le port %d ...\n", port);

    printf("Serveur en attente de connexion client\n");
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
    if (client_socket == -1) {
        perror("Erreur de connexion au serveur");
        safe_close(&server_socket);
        exit(EXIT_FAILURE);
    }
    printf("🟢🟢🟢 Connexion etablie avec succès \n");

    while (1) {
        clear_buffer(buffer, sizeof(buffer));
        int bytes_read = safe_recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_read == -1) {
            break;
        }
        if (strncmp(buffer, "/quit", 5) == 0) {
            printf("[Server 🖥️ ]: Vous serez déconnecté(e)\n");
            break;
        }
        printf("Message recu du client: %s", buffer);
        int sent = send(client_socket, buffer, bytes_read, 0);
        if (sent == -1) {
            perror("Erreur d'envoi");
            break;
        }
    }
    safe_close(&client_socket);
    safe_close(&server_socket);
    return 0;
}

