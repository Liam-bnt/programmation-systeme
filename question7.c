#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>                         // utilisation de snprintf()
#include <time.h>                          // mesure du temps d'exécution
#include <fcntl.h>                         // Q7 : utilisation de open()

#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64                     // taille maximale du prompt
#define MAX_ARGS 64                        // nombre maximal de cases du tableau d'arguments
#define MS_PER_SEC 1000.0                  // conversion des secondes en millisecondes
#define NS_PER_MS 1000000.0                // conversion des nanosecondes en millisecondes

// Fonction permettant de découper la commande en plusieurs mots
// Exemple : "ls -l /tmp" donne argv[0]="ls", argv[1]="-l", argv[2]="/tmp"
static int split_command(char *line, char *argv[MAX_ARGS])
{
    int argc = 0;                         // compteur de mots
    char *token = strtok(line, " ");      // récupération du premier mot

    // Parcours des mots jusqu'à la fin de la commande
    while (token != NULL && argc < MAX_ARGS - 1)
    {
        argv[argc] = token;               // stockage du mot dans le tableau
        argc++;                          // incrémentation du compteur
        token = strtok(NULL, " ");       // récupération du mot suivant
    }

    // Ajout de NULL pour indiquer la fin du tableau
    argv[argc] = NULL;

    // Retourne le nombre de mots trouvés
    return argc;
}

int main(void)
{
    //Description des variables
    char command[BUFFER_SIZE];             //stocke les commandes
    char *argv[MAX_ARGS];                  // tableau des mots de la commande
    char prompt[PROMPT_SIZE] = "enseash % "; // stocke le prompt
    ssize_t n;                            // taille des caractère lu
    int status;                           // status du processus fils
    pid_t pid;                            // Identification du processus
    int argc;                             // nombre de mots de la commande

    struct timespec start, end;            // temps de début et de fin
    double duration;                      // durée d'exécution en ms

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

        // Découpage de la commande en plusieurs mots
        argc = split_command(command, argv);

        // Ignorer les commandes vides et revenir au prompt
        if (argc == 0)
        {
            continue;
        }

        // Récupération du temps avant l'exécution de la commande
        clock_gettime(CLOCK_MONOTONIC, &start);

        // Création d'un processus fils
        pid = fork();

        // Cas du processus fils
        if (pid == 0)
        {
            // Q7 : déclaration des variables pour les redirections
            int i, j, fd;                 // fd : descripteur du fichier

            // Q7 : parcours des arguments pour rechercher '<' et '>'
            for (i = 0; argv[i] != NULL; i++)
            {
                // Q7 : détection d'une redirection d'entrée
                if (strcmp(argv[i], "<") == 0)
                {
                    // Ouverture du fichier en lecture seule
                    fd = open(argv[i + 1], O_RDONLY);

                    // Vérification de l'ouverture du fichier
                    if (fd < 0)
                    {
                        write(STDERR_FILENO, "Error opening input file\n",
                              strlen("Error opening input file\n"));

                        _exit(1);
                    }

                    // Remplacement de l'entrée standard par le fichier
                    dup2(fd, STDIN_FILENO);

                    // Fermeture du descripteur de fichier
                    close(fd);
                }

                // Q7 : détection d'une redirection de sortie
                else if (strcmp(argv[i], ">") == 0)
                {
                    // Ouverture du fichier en écriture seule (O_WRONLY)
                    // Création du fichier s'il n'existe pas (O_CREAT)
                    // Suppression de son ancien contenu (O_TRUNC)
                    // 0644 : droits d'accès au fichier
                    fd = open(argv[i + 1],
                              O_WRONLY | O_CREAT | O_TRUNC, 0644);

                    // Vérification de l'ouverture du fichier
                    if (fd < 0)
                    {
                        write(STDERR_FILENO, "Error opening output file\n",
                              strlen("Error opening output file\n"));

                        _exit(1);
                    }

                    // Remplacement de la sortie standard par le fichier
                    dup2(fd, STDOUT_FILENO);

                    // Fermeture du descripteur de fichier
                    close(fd);
                }

                // Q7 : si ce n'est pas une redirection, argument suivant
                else
                {
                    continue;
                }

                // Q7 : suppression du symbole et du nom du fichier
                // Décalage des arguments de deux cases vers la gauche
                for (j = i; argv[j + 2] != NULL; j++)
                    argv[j] = argv[j + 2];

                // Ajout de NULL pour indiquer la fin du tableau
                argv[j] = NULL;

                // Retour à la position précédente pour vérifier le nouvel argument
                i--;
            }

            // Exécution de la commande avec ses arguments
            // execvp remplace execlp pour utiliser le tableau argv
            execvp(argv[0], argv);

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
                // Récupération du temps après l'exécution de la commande
                clock_gettime(CLOCK_MONOTONIC, &end);

                // Calcul du temps d'exécution en millisecondes
                duration = (end.tv_sec - start.tv_sec) * MS_PER_SEC
                         + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;

                // Vérification si le processus fils s'est terminé normalement
                if (WIFEXITED(status))
                {
                    // Ajout du code de retour et du temps d'exécution dans le prompt
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [exit:%d|%.0fms] %% ",
                             WEXITSTATUS(status), duration);
                }

                // Vérification si le processus fils a été arrêté par un signal
                else if (WIFSIGNALED(status))
                {
                    // Ajout du numéro du signal et du temps d'exécution dans le prompt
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
                snprintf(prompt, PROMPT_SIZE,
                         "enseash [sign:%d|%.0fms] %% ",
                         WTERMSIG(status), duration);
            }
        }
    }
    else
    {
        write(STDERR_FILENO, "Fork error\n",
              strlen("Fork error\n"));
    }
}

return 0;
}
