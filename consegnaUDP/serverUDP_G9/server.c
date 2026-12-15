#include "../udp_comune.h"

static void gestisci_messaggi(Socket socket_server) {
    char testo[DIM_BUFFER];
    while (1) {
        struct sockaddr_in indirizzo_client;
        LunghezzaIndirizzo dimensione_client = sizeof indirizzo_client;
        int byte_ricevuti = (int)recvfrom(socket_server, testo, DIM_BUFFER - 1, 0,
                              (struct sockaddr *)&indirizzo_client, &dimensione_client);
        if (byte_ricevuti < 0) {
            puts("Errore nella ricezione del datagramma.");
            continue;
        }
        testo[byte_ricevuti] = '\0';

        if (strcmp(testo, SALUTO) == 0) {
            struct hostent *dati_client = gethostbyaddr((const char *)&indirizzo_client.sin_addr,
                                                 sizeof indirizzo_client.sin_addr, AF_INET);
            if (dati_client != NULL) {
                printf("%s ricevuto dal client con nomehost: %s\n", testo, dati_client->h_name);
            } else {
                printf("%s ricevuto dal client (nome host non disponibile)\n", testo);
            }
            fflush(stdout);
            strcpy(testo, "OK");
        } else {
            for (int i = 0; i < byte_ricevuti; i++) {
                switch (testo[i]) {
                    case 'a': testo[i] = 'A'; break;
                    case 'e': testo[i] = 'E'; break;
                    case 'i': testo[i] = 'I'; break;
                    case 'o': testo[i] = 'O'; break;
                    case 'u': testo[i] = 'U'; break;
                }
            }
        }
        int lunghezza_risposta = (int)strlen(testo);
        if (sendto(socket_server, testo, lunghezza_risposta, 0,
                   (struct sockaddr *)&indirizzo_client, dimensione_client) != lunghezza_risposta) {
            puts("Errore nell'invio della risposta.");
        }
    }
}

int main(void) {
    if (!avvia_socket()) return EXIT_FAILURE;
    Socket socket_server = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (socket_server == INVALID_SOCKET) {
        puts("Creazione socket fallita.");
        termina_socket();
        return EXIT_FAILURE;
    }
    struct sockaddr_in indirizzo_server = {0};
    indirizzo_server.sin_family = AF_INET;
    indirizzo_server.sin_port = htons(PORTA_SERVER);
    indirizzo_server.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(socket_server, (struct sockaddr *)&indirizzo_server, sizeof indirizzo_server) < 0) {
        puts("Impossibile aprire la porta UDP.");
        closesocket(socket_server);
        termina_socket();
        return EXIT_FAILURE;
    }
    printf("Server UDP in ascolto sulla porta %d\n", PORTA_SERVER);
    fflush(stdout);
    gestisci_messaggi(socket_server);
    closesocket(socket_server);
    termina_socket();
    return EXIT_SUCCESS;
}
