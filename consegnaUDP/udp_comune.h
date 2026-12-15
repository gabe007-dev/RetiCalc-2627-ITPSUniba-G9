#ifndef UDP_COMUNE_H
#define UDP_COMUNE_H

#ifdef _WIN32
#include <winsock2.h>
typedef SOCKET Socket;
typedef int LunghezzaIndirizzo;
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int Socket;
typedef socklen_t LunghezzaIndirizzo;
#define INVALID_SOCKET (-1)
#define closesocket close
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORTA_SERVER 27015
#define DIM_BUFFER 512
#define SALUTO "Ciao!"

static int avvia_socket(void) {
#ifdef _WIN32
    WSADATA dati_winsock;
    return WSAStartup(MAKEWORD(2, 2), &dati_winsock) == 0;
#else
    return 1;
#endif
}

static void termina_socket(void) {
#ifdef _WIN32
    WSACleanup();
#endif
}

#endif
