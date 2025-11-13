#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>      // pour memset, strlen, strerror
#include <netdb.h>
#include <sys/types.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVEURNAME "127.0.0.1"
#define PORT 30000
#define BUFFERSIZE 512

// COULEURS
#define RESET              "\x1b[0m"
#define MAGENTA            "\x1b[35m"

int main(void)
{
    char buffer[BUFFERSIZE];
    int to_server_socket = -1;
    struct sockaddr_in serverSockAddr;
    const char *msg = "Voilà un code très secret qui transite [biloute]";

    /* Ignorer SIGPIPE pour éviter que write() termine le programme si le serveur coupe */
    signal(SIGPIPE, SIG_IGN);

    /* préparation de l'adresse du serveur */
    memset(&serverSockAddr, 0, sizeof(serverSockAddr));
    serverSockAddr.sin_family = AF_INET;
    serverSockAddr.sin_port = htons(PORT);

    /* utiliser inet_pton au lieu d'inet_addr + gethostbyname pour IPv4/IPv6 plus propre */
    if (inet_pton(AF_INET, SERVEURNAME, &serverSockAddr.sin_addr) != 1) {
        /* Si SERVEURNAME n'est pas une adresse littérale, essayer la résolution par nom */
        struct hostent *serverHostEnt = gethostbyname(SERVEURNAME);
        if (serverHostEnt == NULL) {
            fprintf(stderr, "Erreur: impossible de résoudre '%s'\n", SERVEURNAME);
            return EXIT_FAILURE;
        }
        memcpy(&serverSockAddr.sin_addr, serverHostEnt->h_addr, serverHostEnt->h_length);
    }

    /* création de la socket */
    to_server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (to_server_socket < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    /* connexion */
    if (connect(to_server_socket, (struct sockaddr *)&serverSockAddr, sizeof(serverSockAddr)) < 0) {
        perror("connect");
        close(to_server_socket);
        return EXIT_FAILURE;
    }

    /* boucle d'envoi / réception */
    while (1) {
        ssize_t to_write = (ssize_t)strlen(msg);
        ssize_t w = write(to_server_socket, msg, to_write);
        if (w < 0) {
            perror("write");
            break;
        } else if (w != to_write) {
            fprintf(stderr, "Attention: écriture partielle (%zd/%zd octets)\n", w, to_write);
            /* on peut essayer d'envoyer le reste, mais pour simplicité on continue */
        }

        /* attendre 1 seconde avant de lire la réponse */
        sleep(1);

        ssize_t r = read(to_server_socket, buffer, BUFFERSIZE - 1); /* garder place pour '\0' */
        if (r < 0) {
            perror("read");
            break;
        } else if (r == 0) {
            fprintf(stderr, "Connexion fermée par le serveur\n");
            break;
        } else {
            /* s'assurer que la chaîne est terminée */
            if (r >= BUFFERSIZE) r = BUFFERSIZE - 1;
            buffer[r] = '\0';
            printf("... le client a reçu:" MAGENTA " %s" RESET "\n", buffer);
        }
    }

    /* fermeture propre */
    shutdown(to_server_socket, SHUT_RDWR);
    close(to_server_socket);

    return EXIT_SUCCESS;
}
