#include "main.h"

int main(void)
{
    //Affichage du message de bienvenue
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));

    //Détermine commande pour quitter shell
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));

    //Affichage du prompt
    write(STDOUT_FILENO, "enseash % ",
          strlen("enseash % "));

    return 0;
}
