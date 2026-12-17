#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>                         // utilisation de snprintf()
#include <time.h>                          // Q5 : mesure du temps d'exécution

#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64                     // taille maximale du prompt
#define MS_PER_SEC 1000.0                  // Q5 : conversion des secondes en millisecondes
#define NS_PER_MS 1000000.0                // Q5 : conversion des nanosecondes en millisecondes

int main(void)
{
    //Description des variables
    char command[BUFFER_SIZE];             //stocke les commandes
    char prompt[PROMPT_SIZE] = "enseash % "; // stocke le prompt
    ssize_t n;                            // taille des caractère lu
    int status;                           // status du processus fils
    pid_t pid;                            // Identification du processus

    struct timespec start, end;            // Q5 : temps de début et de fin
    double duration;                      // Q5 : durée d'exécution en ms

    //Affichage du message de bienvenue
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));

    //Détermine commande pour quitter shell
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));

    // Boucle infinie permettant de saisir plusieurs commandes
    while (1)
    {
        // Affichage du prompt actualisé
        write(STDOUT_FILENO, prompt, strlen(prompt));

        // Lecture de la commande saisie par l'utilisateur
        n = read(STDIN_FILENO, command, BUFFER_SIZE - 1);

        // Quitter le Shell en cas de Ctrl+D ou d'erreur de lecture
        if (n <= 0)
        {
            // Affichage du message de sortie
            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n",
                  strlen("vous quittez le Shell ENSEA\n"));

            // Sortie de la boucle infinie
            break;
        }

        // Suppression du saut de ligne généré par la touche Entrée
        if (command[n - 1] == '\n')
            command[n - 1] = '\0';
        else
            // Ajout du caractère de fin de chaîne
            command[n] = '\0';

        // Détection de la commande exit
        if (strcmp(command, "exit") == 0)
        {
            // Affichage du message de sortie
            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n",
                  strlen("vous quittez le Shell ENSEA\n"));

            // Sortie de la boucle infinie
            break;
        }

        // Récupération du temps avant l'exécution de la commande (Q5)
        clock_gettime(CLOCK_MONOTONIC, &start);

        // Création d'un processus fils
        pid = fork();

        // Cas du processus fils
        if (pid == 0)
        {
            // Exécution de la commande saisie
            execlp(command, command, NULL);

            // Affichage si l'exécution échoue
            write(STDERR_FILENO, "Command not found\n",
                  strlen("Command not found\n"));

            // Arrêt du processus fils avec un code d'erreur
            _exit(1);
        }

        // Cas du processus père
        else if (pid > 0)
        {
            // Attente fin du processus fils et actualisation du prompt
            if (wait(&status) > 0)
            {
                // Récupération du temps après l'exécution de la commande (Q5)
                clock_gettime(CLOCK_MONOTONIC, &end);

                // Calcul du temps d'exécution en millisecondes (Q5)
                duration = (end.tv_sec - start.tv_sec) * MS_PER_SEC
                         + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;

                // Vérification si le processus fils s'est terminé normalement
                if (WIFEXITED(status))
                {
                    // Ajout du code de retour et du temps d'exécution dans le prompt (Q5)
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [exit:%d|%.0fms] %% ",
                             WEXITSTATUS(status), duration);
                }

                // Vérification si le processus fils a été arrêté par un signal
                else if (WIFSIGNALED(status))
                {
                    // Ajout du numéro du signal et du temps d'exécution dans le prompt (Q5)
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [sign:%d|%.0fms] %% ",
                             WTERMSIG(status), duration);
                }
            }
        }

        // autre: création du processus a échoué
        else
        {
            write(STDERR_FILENO, "Fork error\n",
                  strlen("Fork error\n"));
        }
    }

    return 0;
}
