#include <stdio.h>
#include <stdlib.h>

#define MAX 5  // taille maximale de la file

// Structure de la file
typedef struct {
    int tab[MAX];
    int debut;
    int fin;
    int taille;
} File;

//Initialisation 
void initialiser(File *f) {
    f->debut = 0;
    f->fin = 0;
    f->taille = 0;
}

//  Enfiler (ajouter un élément) 
void enfiler(File *f, int val) {
    if (f->taille == MAX) {
        printf("File pleine !\n");
        return;
    }
    f->tab[f->fin] = val;
    f->fin = (f->fin + 1) % MAX;  
    f->taille++;
}

//  Dépiler (retirer un élément) 
int depiler(File *f) {
    if (f->taille == 0) {
        printf("File vide !\n");
        return -1;
    }
    int val = f->tab[f->debut];
    f->debut = (f->debut + 1) % MAX; 
    f->taille--;
    return val;
}

//  Afficher le contenu 
void afficher(File *f) {
    if (f->taille == 0) {
        printf("File vide\n");
        return;
    }
    printf("Contenu de la file : ");
    for (int i = 0; i < f->taille; i++) {
        int index = (f->debut + i) % MAX;
        printf("%d ", f->tab[index]);
    }
    printf("\n");
}

//  Nombre d'éléments 
int nombreElements(File *f) {
    return f->taille;
}
//  Tester si deux files sont identiques
int filesIdentiques(File *f1, File *f2) {
    if (f1->taille != f2->taille) return 0;

    for (int i = 0; i < f1->taille; i++) {
        int idx1 = (f1->debut + i) % MAX;
        int idx2 = (f2->debut + i) % MAX;
        if (f1->tab[idx1] != f2->tab[idx2]) return 0;
    }
    return 1;
}

//Menu principal 
int main() {
    File f1, f2;
    initialiser(&f1);
    initialiser(&f2);

    // Exemple de test
    enfiler(&f1, 10);
    enfiler(&f1, 20);
    enfiler(&f1, 30);

    enfiler(&f2, 10);
    enfiler(&f2, 20);
    enfiler(&f2, 30);

    printf("File 1 :\n");
    afficher(&f1);

    printf("File 2 :\n");
    afficher(&f2);

    printf("Depiler un element de la file 1 : %d\n", depiler(&f1));
    printf("File 1 apres depilage :\n");
    afficher(&f1);

    printf("Nombre d'elements dans file 1 : %d\n", nombreElements(&f1));

    if (filesIdentiques(&f1, &f2)) {
        printf("Les files sont identiques\n");
    } else {
        printf("Les files sont differentes\n");
    }

    return 0;
}
