CC = gcc
CFLAGS = -Wall -Wextra -Werror

SRC_DIR = client_serveur

all: server client

server: $(SRC_DIR)/server.c $(SRC_DIR)/utils.c
	$(CC) $(CFLAGS) $(SRC_DIR)/server.c $(SRC_DIR)/utils.c -o server

client: $(SRC_DIR)/client.c $(SRC_DIR)/utils.c
	$(CC) $(CFLAGS) $(SRC_DIR)/client.c $(SRC_DIR)/utils.c -o client

clean:
	rm -f server client

re: clean all