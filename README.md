# Chat Client-Serveur (C)

Projet simple de chat client-serveur implémenté en C utilisant les sockets TCP.

## Prérequis

- GCC (GNU Compiler Collection)
- Système Unix-like (Linux/macOS)

## Installation / Build

```bash
make
```

Cela compile les fichiers sources et génère les exécutables `server` et `client`.

## Utilisation

### 1. Lancer le serveur

```bash
./server <port_number>
```

Exemple :
```bash
./server 8080
```

Le serveur écoute sur le port spécifié et attend une connexion client.

### 2. Lancer le client (nouvelle fenêtre/terminal)

```bash
./client <IP_address> <port_number>
```

Exemple (si serveur local) :
```bash
./client 127.0.0.1 8080
```

- Tapez vos messages et appuyez sur Entrée pour envoyer.
- Tapez `/quit` pour quitter.

## Fonctionnalités

- Communication bidirectionnelle en temps réel
- Support d'une connexion client unique (serveur simple)
- Déconnexion propre avec `/quit`

## Commandes utiles

```bash
make clean      # Nettoyer les exécutables
make re         # Recompiler
```

## Structure du projet

```
chat_project/
├── Makefile
├── client          # Exécutable client (généré)
├── server          # Exécutable serveur (généré)
└── client_serveur/
    ├── client.c
    ├── server.c
    ├── utils.c
    └── utils.h
```

Projet prêt à l'emploi ! 🚀
