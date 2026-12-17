#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main(void)
{
    //Description des variables
    char command[BUFFER_SIZE];        //stocke les commandes
    ssize_t n;                        // taille des caractère lu
    int status;                       // status du processus fils
    pid_t pid;                        // Identification du processus

    //Affichage du message de bienvenue
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));

    //Détermine commande pour quitter shell
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));

    // Boucle infinie permettant de saisir plusieurs commandes
    while (1)
    {
        // Affichage du prompt
        write(STDOUT_FILENO, "enseash % ",
              strlen("enseash % "));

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
        {
            command[n - 1] = '\0';
        }
        else
        {
            // Ajout du caractère de fin de chaîne
            command[n] = '\0';
        }

<<<<<<< HEAD
        // Détection de la commande exit
        if (strcmp(command, "exit") == 0)
        {
            // Affichage du message de sortie
            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n",
                  strlen("vous quittez le Shell ENSEA\n"));

            // Sortie de la boucle infinie
=======
        {        if (strcmp(command, "exit") == 0)         // détection de la commande exit

            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n", strlen("vous quittez le Shell ENSEA\n"));  // ⬅ Q3
>>>>>>> 94b7524 (Question 7)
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
            // Attente fin du processus fils
            wait(&status);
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
