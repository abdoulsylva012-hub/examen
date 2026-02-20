#include <stdio.h>
#include <stdlib.h>

typedef struct Element Element;
struct Element
{
    int nombre;
    Element *suivant;
};

typedef struct File File;
struct File
{
    Element *sommet;
    Element *queue; 
};


File *initialisation()
{
    File *file = malloc(sizeof(*file));
    if (file == NULL){
        exit(EXIT_FAILURE);
    }

    file->sommet = NULL;
    file->queue = NULL;

    return file;
}

// fonction pour enfiler une valeur
void enfiler(File *file, int nombre)
{
    if (file == NULL)
        exit(EXIT_FAILURE);

    Element *nouveau = malloc(sizeof(*nouveau));
    if (nouveau == NULL)
        exit(EXIT_FAILURE);

    nouveau->nombre = nombre;
    nouveau->suivant = NULL;

    if (file->queue != NULL)
    {
        file->queue->suivant = nouveau;
    }
    file->queue = nouveau;

    if (file->sommet == NULL)
    {
        file->sommet = nouveau;
    }
}

// fonction pour defiler une valeur
int defiler(File *file)
{
    if (file == NULL || file->sommet == NULL)
        exit(EXIT_FAILURE);

    int nombre = file->sommet->nombre;
    Element *tmp = file->sommet;

    file->sommet = file->sommet->suivant;
    
    if (file->sommet == NULL)
    {
        file->queue = NULL;
    }

    free(tmp);
    return nombre;
}

// fonction affichage
void afficherFile(File *file)
{
    if (file == NULL)
    {
        exit(EXIT_FAILURE);
    }
    Element *actuel = file->sommet;

    while (actuel != NULL)
    {
        printf("%d\n", actuel->nombre);
        actuel = actuel->suivant;
    }

    printf("\n");
}

// main
int main()
{
    File *file = initialisation();
    
    printf("Enfiler 10, 20:\n");
    enfiler(file, 10);
    enfiler(file, 20);
    
    printf("Contenu:\n");
    afficherFile(file);
    
    printf("Defiler un element: %d\n", defiler(file));
    
    printf("Contenu final:\n");
    afficherFile(file);
    
    return 0;
}
