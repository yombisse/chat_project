#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int create_socket(void);
int parse_port(const char *str);

void init_addr(struct sockaddr_in *addr, const char *ip, int port);
void set_reuse_addr(int sock);

void clear_buffer(char *buf, size_t size);

int safe_recv(int sock, char *buf, size_t len, int flags);

void close_socket(int sock);
void safe_close(int *sock_ptr);

#endif