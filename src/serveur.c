#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define FFLUSH_MY_STDIN() {int _c_; while ((_c_ = getchar()) != '\n' && _c_ != EOF){}}
#define BUFFERSIZE 512
#define PORT 30000

// COULEURS
#define RESET   "\x1b[0m"
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"

void deroute(int sig);

int main(void)
{
    char *reponse = "Merci j'ai bien reçu votre message [super biloute]";
    char buffer[BUFFERSIZE];
    unsigned int mon_address_longueur;
    int client_socket, ma_socket;
    int num = 0; // Numéro du client

    struct sockaddr_in mon_address, client_address;
    struct sigaction action;

    // --- Configuration du gestionnaire de signaux ---
    memset(&action, 0, sizeof(struct sigaction));
    action.sa_handler = deroute;
    sigemptyset(&(action.sa_mask));
    action.sa_flags = 0;
    sigaction(SIGINT, &action, NULL);
    sigaction(SIGCHLD, &action, NULL);

    // --- Préparation de la structure d’adresse ---
    memset(&mon_address, 0, sizeof(mon_address));
    mon_address.sin_port = htons(PORT);
    mon_address.sin_family = AF_INET;
    mon_address.sin_addr.s_addr = htonl(INADDR_ANY);

    // --- Création de la socket ---
    if ((ma_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Erreur création socket");
        exit(EXIT_FAILURE);
    }

    // --- Réutilisation rapide du port ---
    int opt = 1;
    setsockopt(ma_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // --- Association adresse/port ---
    if (bind(ma_socket, (struct sockaddr *)&mon_address, sizeof(mon_address)) < 0) {
        perror("Erreur bind()");
        close(ma_socket);
        exit(EXIT_FAILURE);
    }

    // --- Mise en écoute ---
    if (listen(ma_socket, 5) < 0) {
        perror("Erreur listen()");
        close(ma_socket);
        exit(EXIT_FAILURE);
    }

    printf(GREEN "Serveur démarré sur le port %d ...\n" RESET, PORT);

    // --- Boucle d’attente des connexions ---
    mon_address_longueur = sizeof(client_address);

    while (1)
    {
        client_socket = accept(ma_socket, (struct sockaddr *)&client_address, &mon_address_longueur);
        if (client_socket < 0) {
            perror("Erreur accept()");
            continue;
        }

        num++;
        pid_t pid = fork();

        if (pid < 0) {
            perror("Erreur fork()");
            close(client_socket);
            continue;
        }

        if (pid == 0) { // Processus fils
            close(ma_socket);

            printf("\nConnexion [%d] avec le client (PID fils=%d, père=%d)\n", num, getpid(), getppid());

            while (1) {
                memset(buffer, 0, BUFFERSIZE);
                ssize_t bytes_read = read(client_socket, buffer, BUFFERSIZE - 1);
                if (bytes_read <= 0) {
                    perror("Erreur lecture client");
                    break;
                }

                printf("... le serveur a reçu :" RED " %s" RESET "\n", buffer);

                sleep(1);

                if (write(client_socket, reponse, strlen(reponse) + 1) <= 0) {
                    perror("Erreur écriture vers client");
                    break;
                }
            }

            shutdown(client_socket, SHUT_RDWR);
            close(client_socket);
            printf("Terminaison connexion [%d] (PID fils=%d, père=%d)\n", num, getpid(), getppid());
            exit(EXIT_SUCCESS);
        }
        else { // Processus père
            close(client_socket);
        }
    }

    shutdown(ma_socket, SHUT_RDWR);
    close(ma_socket);

    return EXIT_SUCCESS;
}

/*
 * Fonction de gestion des signaux :
 * - SIGCHLD : récupération des processus fils terminés
 * - SIGINT  : demande de confirmation avant arrêt du serveur
 */
void deroute(int sig)
{
    if (sig == SIGCHLD) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);
        if (pid > 0) {
            printf(GREEN "Processus fils terminé : %d\n" RESET, pid);
        }
        return;
    }
    else if (sig == SIGINT) {
        printf(GREEN "\tLe signal %s=%d a été reçu !\n" RESET, strsignal(sig), sig);
        printf(RED "\tOUUPPPSS, vous avez tapé Ctrl-C?\n"
                   "\tVoulez-vous réellement quitter ? [y/n]" RESET "\n");

        int c = getchar();
        FFLUSH_MY_STDIN();

        if (c == 'y' || c == 'Y') {
            kill(0, SIGTERM); // Termine tous les processus du groupe
            printf(GREEN "Arrêt du serveur...\n" RESET);
            exit(EXIT_SUCCESS);
        }
    }
}
