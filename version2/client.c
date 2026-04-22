#include "../utils/utils.h"
#include <sys/socket.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <IP_address> <port_number>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *ip = argv[1];
    int port = parse_port(argv[2]);
    if (port == -1) {
        exit(EXIT_FAILURE);
    }

    int sock = -1;
    struct sockaddr_in server_addr;
    char buffer[1024];

    sock = create_socket();
    printf("Socket du client créé avec succes!\n");

    init_addr(&server_addr, ip, port);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Erreur de connection du socket client au serveur!");
        safe_close(&sock);
        exit(EXIT_FAILURE);
    }

    printf("Connecté au serveur %s:%d (Version 2)\n", ip, port);

    while (1) {
        clear_buffer(buffer, sizeof(buffer));
        printf("Moi 👤 : ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            perror("EOF (Ctrl+D)");
            break;
        }
        if (strcmp(buffer, "/quit\n") == 0) {
            printf("[Server 🖥️ ]: Vous serez déconnecté(e)\n");
            break;
        }
        int sent = send(sock, buffer, strlen(buffer), 0);
        if (sent == -1) {
            perror("Erreur send");
            break;
        }
        clear_buffer(buffer, sizeof(buffer));
        if (safe_recv(sock, buffer, sizeof(buffer), 0) == -1) {
            break;
        }
        printf("server 🖥️ : %s", buffer);
    }
    printf("Connection terminnée,Au revoir 👋!\n");
    safe_close(&sock);
    return 0;
}
