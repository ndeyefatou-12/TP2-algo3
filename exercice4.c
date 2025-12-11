#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//  Structure client (node)
typedef struct Client {
    int num_compte;
    char nom[30];
    char prenom[30];
    float solde;
    struct Client *suivant;
} Client;

//  File de clients 
typedef struct {
    Client *tete;
    Client *queue;
} FileClients;

//  Initialiser la file
FileClients* initialiserFile() {
    FileClients *f = malloc(sizeof(FileClients));
    if (!f) {
        printf("Erreur allocation memoire\n");
        exit(1);
    }
    f->tete = NULL;
    f->queue = NULL;
    return f;
}

// Ajouter un client (enfiler)
void ajouterClient(FileClients *f, int num, char *nom, char *prenom, float solde) {
    Client *nouveau = malloc(sizeof(Client));
    if (!nouveau) {
        printf("Erreur allocation\n");
        exit(1);
    }
    nouveau->num_compte = num;
    strcpy(nouveau->nom, nom);
    strcpy(nouveau->prenom, prenom);
    nouveau->solde = solde;
    nouveau->suivant = NULL;

    if (f->queue == NULL) { // file vide
        f->tete = f->queue = nouveau;
    } else {
        f->queue->suivant = nouveau;
        f->queue = nouveau;
    }
}

//  Servir un client (dépiler) 
Client* servirClient(FileClients *f) {
    if (f->tete == NULL) {
        printf("Aucun client en attente !\n");
        return NULL;
    }

    Client *temp = f->tete;
    f->tete = f->tete->suivant;
    if (f->tete == NULL) f->queue = NULL;

    return temp;
}

//  Afficher tous les clients 
void afficherClients(FileClients *f) {
    if (f->tete == NULL) {
        printf("Aucun client en attente.\n");
        return;
    }

    Client *courant = f->tete;
    printf("Clients en attente :\n");
    while (courant) {
        printf("Compte : %d, Nom : %s %s, Solde : %.2f\n",
               courant->num_compte, courant->nom, courant->prenom, courant->solde);
        courant = courant->suivant;
    }
}

//  Menu principal 
int main() {
    FileClients *file = initialiserFile();
    int choix;
    int num;
    char nom[30], prenom[30];
    float solde;

    do {
        printf("\n--- MENU BANQUE ---\n");
        printf("1. Ajouter un client\n");
        printf("2. Servir un client\n");
        printf("3. Afficher tous les clients\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                printf("Num compte : "); scanf("%d", &num);
                printf("Nom : "); scanf("%s", nom);
                printf("Prenom : "); scanf("%s", prenom);
                printf("Solde : "); scanf("%f", &solde);
                ajouterClient(file, num, nom, prenom, solde);
                break;

            case 2: {
                Client *c = servirClient(file);
                if (c) {
                    printf("Client servi : %s %s, Compte %d, Solde %.2f\n",
                           c->nom, c->prenom, c->num_compte, c->solde);
                    free(c); // libération mémoire
                }
                break;
            }

            case 3:
                afficherClients(file);
                break;

            case 0:
                printf("Fin du programme.\n");
                break;

            default:
                printf("Choix invalide !\n");
        }
    } while (choix != 0);

    // Libération mémoire restante
    Client *tmp;
    while ((tmp = servirClient(file)) != NULL)
        free(tmp);
    free(file);

    return 0;
}
