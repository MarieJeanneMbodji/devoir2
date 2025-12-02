#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <getopt.h>
#include <time.h>




int main(int argc, char *argv[]){
    if(argc < 2){
        perror("erreur nbre d'arguments insuffisants");
        printf("Usage: %s + -c || -a + -d entier + -f nomfichier + -b(par défaut) || -t(optionnel)", argv[0]);

        return 0;
    }
    int opt, dim;
    char *fichier=NULL;
    int fd;
    int creation=0;
    int affichage =0;
    int mode_txt=0, mode_binaire=1;

    while ((opt= getopt(argc, argv, "cad:f:tb")) != -1)
    {
        switch (opt)
        {
        case 'd': //on réccupère la dimension
            dim = atoi(optarg);
            break;
        
        case 'f': //le nom du fichier
            fichier=optarg;
            break;

        case 'c': //création de la matrice
            creation=1;        
            break;
        case 'a': //afficher le contenu du fichier
            affichage=1;
            break;
        
        case 't':
             mode_txt =1;
             mode_binaire=0;
             
            break;

        case 'b':
             mode_txt =0;
             mode_binaire=1;
            break;
        
        default:
            perror("erreur");
            exit(0);
            break;
        }
    }

    //la création de la matrice
    if (creation) {
        int fd = open(fichier, O_WRONLY | O_CREAT | O_EXCL);
        if (fd == -1) {
            perror("Erreur d'ouverture du fichier");
            exit(0);
        }

        int **mat = malloc(dim * sizeof(int*));
        for (int i = 0; i < dim; i++){
            mat[i] = malloc(dim * sizeof(int));
        }
        srand(time(NULL));

        for (int i = 0; i < dim; i++) {
            for (int j = 0; j < dim; j++) {
                mat[i][j] = rand() % 10;

                if (mode_binaire){
                    write(fd, &mat[i][j], sizeof(int));
                }
                else{
                    dprintf(fd, "%d ", mat[i][j]);
                }
            }
            if (mode_txt){ dprintf(fd, "\n");}
        }

        close(fd);
    }

    //affichage
    if (affichage) {
        int fd = open(fichier, O_RDONLY);
        if (fd == -1) {
            perror("Erreur ");
            exit(0);
        }

        int **mat = malloc(dim * sizeof(int*));
        for (int i = 0; i < dim; i++)
            mat[i] = malloc(dim * sizeof(int));

        printf("Affichage :\n");

        for (int i = 0; i < dim; i++) {
            for (int j = 0; j < dim; j++) {
                if (mode_binaire)
                    read(fd, &mat[i][j], sizeof(int));
                else
                    fscanf(fdopen(fd, "r"), "%d", &mat[i][j]);

                printf("%d ", mat[i][j]);
            }
            printf("\n");
        }

        close(fd);
    }

    return 0;
    
}









