#include "../tcp_comune.h"

static int leggi_tastiera(char riga[DIM_BUFFER]) {
    if (fgets(riga, DIM_BUFFER, stdin) == NULL) {
        return 0;
    }
    if (strchr(riga, '\n') != NULL) {
        return 1;
    }
    if (feof(stdin) && strlen(riga) < DIM_BUFFER - 1) {
        strcat(riga, "\n");
        return 1;
    }
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
    return -1;
}

static int scambia_messaggi(Socket server) {
    char riga[DIM_BUFFER];
    if (!ricevi_riga(server, riga) || strcmp(riga, SALUTO) != 0) {
        return 0;
    }
    puts(riga);

    while (1) {
        printf("Inserisci n1 n2 n3: ");
        fflush(stdout);
        int lettura = leggi_tastiera(riga);
        if (lettura == 0) {
            return 1;
        }
        if (lettura < 0) {
            puts("Scrivi tre interi separati da spazi.");
            continue;
        }

        if (!invia_riga(server, riga) || !ricevi_riga(server, riga)) {
            return 0;
        }
        puts(riga);
        if (strcmp(riga, "QUIT") == 0) {
            return 1;
        }
    }
}

int main(void) {
    char riga[DIM_BUFFER], ip[16], altro;
    int porta;
    printf("IP del server: ");
    fflush(stdout);
    if (leggi_tastiera(riga) != 1 ||
        sscanf(riga, "%15s %c", ip, &altro) != 1) {
        puts("Indirizzo IP non valido.");
        return EXIT_FAILURE;
    }
    printf("Porta del server: ");
    fflush(stdout);
    if (leggi_tastiera(riga) != 1 ||
        sscanf(riga, "%5d %c", &porta, &altro) != 1 || porta < 1 || porta > 65535) {
        puts("Inserisci una porta da 1 a 65535.");
        return EXIT_FAILURE;
    }

    if (!avvia_socket()) {
        puts("Errore nell'avvio delle socket.");
        return EXIT_FAILURE;
    }

    struct sockaddr_in indirizzo = {0};
    indirizzo.sin_family = AF_INET;
    indirizzo.sin_addr.s_addr = inet_addr(ip);
    indirizzo.sin_port = htons((unsigned short)porta);
    if (indirizzo.sin_addr.s_addr == INADDR_NONE) {
        puts("Indirizzo IP non valido.");
        termina_socket();
        return EXIT_FAILURE;
    }

    Socket server = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == SOCKET_NON_VALIDA) {
        puts("Creazione della socket fallita.");
        termina_socket();
        return EXIT_FAILURE;
    }

    int esito = EXIT_FAILURE;
    if (connect(server, (struct sockaddr *)&indirizzo, sizeof indirizzo) < 0) {
        puts("Connessione al server fallita.");
    } else if (scambia_messaggi(server)) {
        esito = EXIT_SUCCESS;
    } else {
        puts("Scambio con il server interrotto.");
    }

    closesocket(server);
    termina_socket();
    return esito;
}
