#include  <stdio.h>
#include  <stdlib.h>
// les structures
typedef struct node{
    int valeur;
    struct node *suivant;

}node;
typedef struct {
    node *sommet;
}pile;
// la fonction pile
pile* initialiserpile(){
    pile *p = malloc(sizeof(pile));
    if (p==NULL){
        printf("erreur d'allocation memoire \n");
        exit(1);
     }
p->sommet = NULL;
return p;
}
// empiler (push)
void empiler (pile *p , int valeur ){
    node *nouveau = malloc (sizeof(node));
    if (!nouveau){
        printf("erreur allocation \n");
        exit(1);
    }
    nouveau->valeur = valeur;
    nouveau->suivant = p->sommet;
    p->sommet = nouveau;
}
//  depiler 
int  depiler (pile*p){
    if(p->sommet ==NULL){
        printf("la pile est vide");
        return -1;
        node *temp = p->sommet;
        int valeur = temp->valeur;
        p->sommet = temp->suivant;
        free(temp);
        return valeur;

    }

}
// afficher la pile
void afficherpile (pile *p){
    node *courant =  p->sommet;
    if (courant ==NULL){
        printf("pile vide");
        return;
    }
    printf("contenue de la pile:");
    while(courant != NULL){
        printf("%d",courant -> valeur);
        courant = courant ->suivant;
    }
    printf("\n");

}
// retourner le nombre d'element
int taillepile (pile *p){
    int count =0;
    node *courant =  p->sommet;
    while (courant != NULL){
        count++;
        courant = courant ->suivant;

    } 
    return count;
}
// tester si les deux piles sont identiques
int pileidentiques(pile *p1,pile *p2){
    node *a = p1->sommet;
    node *b = p2->sommet;
    while (a != NULL && b != NULL){
        if (a ->valeur != b->valeur)
        return 0;
        a =a ->suivant;
        b = b ->suivant;
    }
    return (a == NULL && b == NULL);    


}
//  MENU PRINCIPALE
int main() {
    pile *p = initialiserpile();
    int choix, valeur;

    do {
        printf("\n--- MENU ---\n");
        printf("1. Empiler\n");
        printf("2. Depiler\n");
        printf("3. Afficher\n");
        printf("0. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        if (choix == 1) {
            printf("Valeur : ");
            scanf("%d", &valeur);
            empiler(p, valeur);
        }

        else if (choix == 2) {
            valeur = depiler(p);
            if (valeur != -1)
                printf("Depile : %d\n", valeur);
        }

        else if (choix == 3) {
            afficherpile(p);
        }

    } while (choix != 0);

    return 0;
}
