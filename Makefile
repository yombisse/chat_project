CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

UTILS_OBJ = utils/utils.o

utils/utils.o: utils/utils.c utils/utils.h
	$(CC) $(CFLAGS) -c utils/utils.c -o $@

cs_client: client_serveur/client.c $(UTILS_OBJ)
	$(CC) $(CFLAGS) client_serveur/client.c $(UTILS_OBJ) -o cs_client

cs_server: client_serveur/server.c $(UTILS_OBJ)
	$(CC) $(CFLAGS) client_serveur/server.c $(UTILS_OBJ) -o cs_server

v2_client: version2/client.c $(UTILS_OBJ)
	$(CC) $(CFLAGS) version2/client.c $(UTILS_OBJ) -o v2_client

v2_server: version2/server.c $(UTILS_OBJ)
	$(CC) $(CFLAGS) version2/server.c $(UTILS_OBJ) -o v2_server

all: cs_client cs_server v2_client v2_server

clean:
	rm -f cs_client cs_server v2_client v2_server utils/*.o

re: clean all

.PHONY: all clean re cs_client cs_server v2_client v2_server

