Question1 :
On cherche à afficher un message de bienvenue, les instructions permettant de quitter le shell ainsi que le prompt enseash %.
Pour réaliser cet affichage, on appelle la fonction write() (car on a pas le droit au printf) qui prend trois arguments :
- Le descripteur de fichier STDOUT_FILENO, correspondant à la sortie standard.
- La chaîne de caractères que nous souhaitons afficher.
- Le nombre d’octets à écriremesurer grace à la fonction strlen().
Nous utilisons les bibliothèques unistd.h et string.h, permettant respectivement d’accéder aux fonctions write() et strlen().
Une fois le programme réalisé, nous le compilons à l’aide de la commande suivante :
gcc -x c question1 -o enseash
Après exécution, nous constatons que les messages et le prompt s’affichent bien.

Question 2:
Question1 :
On cherche à afficher un message de bienvenue, les instructions permettant de quitter le shell ainsi que le prompt enseash %.
Pour réaliser cet affichage, on appelle la fonction write() (car on a pas le droit au printf) qui prend trois arguments :
    • Le descripteur de fichier STDOUT_FILENO, correspondant à la sortie standard.
    • La chaîne de caractères que nous souhaitons afficher.
    • Le nombre d’octets à écriremesurer grace à la fonction strlen().
Nous utilisons les bibliothèques unistd.h et string.h, permettant respectivement d’accéder aux fonctions write() et strlen().
Une fois le programme réalisé, nous le compilons à l’aide de la commande suivante :
gcc -x c question1 -o enseash
Après exécution, nous constatons que les messages et le prompt s’affichent bien.

Question 2 :
a) On cherche à faire en sorte que l’utilisateur doit saisir une commande, puis l’exécuter et de revenir au prompt pour saisir une nouvelle commande.
Pour récupérer la commande saisie par l’utilisateur, nous utilisons l’appel de la fonction read(), qui prend trois arguments :
- Le descripteur STDIN_FILENO, correspondant à l’entrée standard (descripteur 0).
- Un tableau de caractères command, permettant de stocker la commande saisie.
- Le nombre maximal d’octets à lire.
Attention : On doit définir une taille de mémoire de 1024 octets pour stocker la commande. La fonction read() renvoie le nombre d’octets effectivement lus, que nous stockons dans une variable n.
Lorsque l’utilisateur valide sa commande en appuyant sur Entrée, le caractère \n est également enregistré. Nous remplaçons donc ce caractère par \0 afin d’obtenir une chaîne de caractères exploitable en langage C.

b)
Pour exécuter la commande sans interrompre notre shell, nous utilisons trois fonctions étudiées en cours : fork(), execlp() et wait().
La fonction fork() permet de créer un processus fils en dupliquant le processus père. Elle fonctionne avec :
- pid = 0 : nous sommes dans le processus fils.
- pid > 0 : nous sommes dans le processus père.
- pid = -1 : une erreur est survenue lors de la création du processus.
Dans le processus fils, nous utilisons la fonction execlp(). Lp permet de remplacer le programme courant par la commande saisie. Cette fonction permet notamment de rechercher automatiquement le programme dans les répertoires.
Dans le processus père, nous utilisons la fonction wait() afin d’attendre la fin de l’exécution du processus fils. Cette synchronisation permet d’éviter que le shell ne reprenne la main avant la fin de la commande.
En cas d’échec de l’exécution, un message d’erreur est affiché sur la sortie d’erreur standard STDERR_FILENO, puis le processus fils est terminé à l’aide de la fonction _exit().

c)
Afin de permettre l’exécution successive de plusieurs commandes, nous devons intégrer les étapes précédentes dans une boucle while.
Le message d’accueil reste en dehors de cette boucle afin de n’être affiché qu’une seule fois au démarrage du shell.
Le système fonctionne bien et correspond au principe du REPL (Read–Eval–Print Loop).

Question 3:
