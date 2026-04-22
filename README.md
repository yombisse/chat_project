# Chat Client-Serveur Multi-Versions (C)

Architecture propre et maintenable :
- Chaque version a son **client.c** et **server.c** dédié
- Tous partagent un seul **utils.c** / **utils.h**
- **Makefile unique** pour toutes les versions (utils.o partagé)
- **README unique**

## Compilation (résout conflits)

La Makefile compile utils.o une fois, puis link séparément pour chaque binaire (pas de doublons main/symbols).

```
make all       # Tous : cs_client cs_server v2_client v2_server
make cs_client
make cs_server
make v2_client
make v2_server
make clean
make re
```

## Utilisation

### Version Basique (client_serveur) - 1:1 Chat

**Serveur :**
\`\`\`
./cs_server <port>
ex: ./cs_server 8080
\`\`\`

**Client :**
\`\`\`
./cs_client <ip> <port>
ex: ./cs_client 127.0.0.1 8080
\`\`\`

### Version 2 (version2) - Améliorée

**Client :**
\`\`\`
./v2_client <ip> <port>
\`\`\`

**Serveur :**
\`\`\`
./v2_server <port>
ex: ./v2_server 8080
\`\`\` (Multi-clients prêt, boucle à compléter)

**Commun :**
- Tapez messages + Entrée
- `/quit` pour quitter proprement

## Structure du projet

\`\`\`
chat_project/
├── Makefile
├── README.md
├── TODO.md
├── utils/
│   ├── utils.c     # Shared
│   └── utils.h     # Shared
├── client_serveur/
│   ├── client.c    # → cs_client
│   └── server.c    # → cs_server
└── version2/
    ├── client.c    # → v2_client
    └── server.c    # → v2_server (multi)
\`\`\`

## Prérequis
- GCC
- Linux/Unix

Projet prêt ! `make all` pour tester.
