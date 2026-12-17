#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>                         // Q4 : utilisation de snprintf()

#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64                     // Q4 : taille maximale du prompt

int main(void)
{
    //Description des variables
    char command[BUFFER_SIZE];             //stocke les commandes
    char prompt[PROMPT_SIZE] = "enseash % "; // Q4 : stocke le prompt
    ssize_t n;                            // taille des caractère lu
    int status;                           // status du processus fils
    pid_t pid;                            // Identification du processus

    //Affichage du message de bienvenue
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));

    //Détermine commande pour quitter shell
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));

    // Boucle infinie permettant de saisir plusieurs commandes
    while (1)
    {
        // Affichage du prompt actualisé (Q4)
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
            // Attente fin du processus fils et actualisation du prompt (Q4)
            if (wait(&status) > 0)
            {
                // Vérification si le processus fils s'est terminé normalement (Q4)
                if (WIFEXITED(status))
                {
                    // Ajout du code de retour dans le prompt (Q4)
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [exit:%d] %% ",
                             WEXITSTATUS(status));
                }

                // Vérification si le processus fils a été arrêté par un signal (Q4)
                else if (WIFSIGNALED(status))
                {
                    // Ajout du numéro du signal dans le prompt (Q4)
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [sign:%d] %% ",
                             WTERMSIG(status));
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
            // Attente fin du processus fils et actualisation du prompt (Q4)
            if (wait(&status) > 0)
            {
                // Vérification si le processus fils s'est terminé normalement (Q4)
                if (WIFEXITED(status))
                {
                    // Ajout du code de retour dans le prompt (Q4)
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [exit:%d] %% ",
                             WEXITSTATUS(status));
                }

                // Vérification si le processus fils a été arrêté par un signal (Q4)
                else if (WIFSIGNALED(status))
                {
                    // Ajout du numéro du signal dans le prompt (Q4)
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [sign:%d] %% ",
                             WTERMSIG(status));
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
