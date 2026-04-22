
```markdown
# Chat Client-Serveur Multi-Versions en C (Sockets TCP)

Projet de Programmation Système (ECU)

Ce projet implémente progressivement une application de chat client/serveur en C en respectant une approche **incrémentale par versions**, conformément au cahier de charge.

---

##  Architecture du projet

- Chaque version possède son **client.c** et **server.c** dédiés
- Toutes les versions partagent un unique **utils.c / utils.h**
- Un **Makefile unique** compile l'ensemble sans conflits
- Un **README unique** documente tout le projet

```

chat_project/
├── Makefile
├── README.md
├── utils/
│   ├── utils.c
│   └── utils.h
├── client_serveur/      # Version 1 (mono client)
│   ├── client.c
│   └── server.c
└── version2/            # Version 2 (multi-clients avec select)
├── client.c
└── server.c

````

---

## ⚙️ Compilation

Le Makefile compile `utils.o` une seule fois puis le lie à chaque version.

```bash
make all
make cs_client
make cs_server
make v2_client
make v2_server
make clean
make re
````

---

##  Utilisation

### 🔹 Version 1 — Chat simple 1:1

**Serveur**

```bash
./cs_server <port>
./cs_server 8080
```

**Client**

```bash
./cs_client <ip> <port>
./cs_client 127.0.0.1 8080
```

---

### 🔹 Version 2 — Serveur multi-clients (select)

**Serveur**

```bash
./v2_server <port>
./v2_server 8080
```

**Client**

```bash
./v2_client <ip> <port>
```

---

## Commandes

* Envoyer un message : taper le texte + Entrée
* Quitter proprement : `/quit`

---

## 🛠️ Prérequis

* GCC
* Linux / Unix
* Sockets TCP/IP

---

## 🎯 Objectif pédagogique

Ce projet permet de maîtriser :

* Les sockets TCP en C
* La gestion multi-clients avec `select()`
* La conception d’une architecture réutilisable
* La structuration d’un projet système propre et maintenable

```

