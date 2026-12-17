#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main(void)
{
    char command[BUFFER_SIZE];
    ssize_t n;
    int status;
    pid_t pid;

    //Afficher le texte
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));

    while (1)
    {
        write(STDOUT_FILENO, "enseash % ",
              strlen("enseash % "));

        // lire la commande
        n = read(STDIN_FILENO, command, BUFFER_SIZE - 1);    // nombre d'octets lus
            // erreur : n = -1, ctrl+D : n = 0
        if (n <= 0)   // gestion du Ctrl+D
        {
            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n", strlen("vous quittez le Shell ENSEA\n"));  // ⬅ Q3
            break;
        }

        // Remove the newline
        if (command[n - 1] == '\n')
        {
            command[n - 1] = '\0';
        }
        else
        {
            command[n] = '\0';
        }
        // read() récupère aussi le '\n' de la touche Entrée donc on le remplace par '\0', 
        // qui est le repère de strcmp pour savoir où s'arrêter

        if (strcmp(command, "exit") == 0)         // détection de la commande exit
        {
            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n", strlen("vous quittez le Shell ENSEA\n"));  // ⬅ Q3
            break;
        }

        // copie du Shell
        pid = fork();   // crée une copie du shell, execlp agit sur la copie
                        // le shell original continue de tourner grâce à wait()

        if (pid == 0)
        {
            execlp(command, command, NULL);    
            //transforme le contenu du Shell (texte) en son programme
            
            write(STDERR_FILENO, "Command not found\n",
                  strlen("Command not found\n"));

            _exit(1);
        }
        else if (pid > 0)
        {
            wait(&status);
        }
        else
        {
            write(STDERR_FILENO, "Fork error\n",
                  strlen("Fork error\n"));
        }
    }

    return 0;
}
