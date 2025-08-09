#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PARKING 5

//structure de voiture
typedef struct {
    char immatriculation[20];
    char modele[20];
    char heureEntree[10];
} Voiture;

//pile pour le parking
typedef struct Pile {
    Voiture v;
    struct Pile* suivant;
} Pile;

Pile* parking = NULL;
int nbVoitures = 0;

//file d'attente si parking plein
typedef struct File {
    Voiture v;
    struct File* suivant;
} File;

File *tete = NULL, *queue = NULL;

//liste circulaire pour les niveaux
typedef struct Niveau {
    int num;
    struct Niveau* suivant;
} Niveau;

Niveau* creerNiveaux(int n) {
    Niveau *debut = NULL, *temp = NULL, *dernier = NULL;
    for (int i = 1; i <= n; i++) {
        temp = (Niveau*)malloc(sizeof(Niveau));
        temp->num = i;
        temp->suivant = NULL;

        if (debut == NULL)
            debut = temp;
        else
            dernier->suivant = temp;

        dernier = temp;
    }
    if (dernier) dernier->suivant = debut; // rend circulaire
    return debut;
}

//ajouter une voiture
void ajouterVoiture() {
    Voiture v;
    printf("Entrer immatriculation : ");
    scanf("%s", v.immatriculation);
    printf("Entrer modèle : ");
    scanf("%s", v.modele);
    printf("Heure d'entrée : ");
    scanf("%s", v.heureEntree);

    if (nbVoitures < MAX_PARKING) {
        Pile* nouv = (Pile*)malloc(sizeof(Pile));
        nouv->v = v;
        nouv->suivant = parking;
        parking = nouv;
        nbVoitures++;
        printf("Voiture ajoutée dans le parking.\n");
    } else {
        File* nouvFile = (File*)malloc(sizeof(File));
        nouvFile->v = v;
        nouvFile->suivant = NULL;

        if (queue == NULL) {
            tete = queue = nouvFile;
        } else {
            queue->suivant = nouvFile;
            queue = nouvFile;
        }
        printf("Parking plein. Voiture mise en attente.\n");
    }
}

//affichage des voitures dans le parking
void afficherParking() {
    Pile* tmp = parking;
    if (!tmp) {
        printf("Parking vide.\n");
        return;
    }
    printf("Voitures dans le parking :\n");
    while (tmp) {
        printf("- %s | %s | %s\n", tmp->v.immatriculation, tmp->v.modele, tmp->v.heureEntree);
        tmp = tmp->suivant;
    }
}

//retirer la dernière voiture entrée
void retirerVoiture() {
    if (!parking) {
        printf("Parking vide.\n");
        return;
    }

    Pile* tmp = parking;
    parking = parking->suivant;
    printf("Voiture sortie : %s\n", tmp->v.immatriculation);
    free(tmp);
    nbVoitures--;

    //ajouter depuis file si possible
    if (tete) {
        File* f = tete;
        tete = tete->suivant;
        if (tete == NULL) queue = NULL;

        Pile* nv = (Pile*)malloc(sizeof(Pile));
        nv->v = f->v;
        nv->suivant = parking;
        parking = nv;
        nbVoitures++;
        printf("Voiture de la file entrée dans le parking : %s\n", f->v.immatriculation);
        free(f);
    }
}

//affichage de la file d'attente
void afficherAttente() {
    File* tmp = tete;
    if (!tmp) {
        printf("Aucune voiture en attente.\n");
        return;
    }
    printf("Voitures en attente :\n");
    while (tmp) {
        printf("- %s | %s | %s\n", tmp->v.immatriculation, tmp->v.modele, tmp->v.heureEntree);
        tmp = tmp->suivant;
    }
}

//affichage des niveaux de parking
void afficherNiveaux(Niveau* debut, int tours) {
    Niveau* tmp = debut;
    printf("Niveaux du parking :\n");
    for (int i = 0; i < tours; i++) {
        printf("- Niveau %d\n", tmp->num);
        tmp = tmp->suivant;
    }
}

//Menu principal
int main() {
    int choix;
    Niveau* niveaux = creerNiveaux(3);

    do {
        printf("\n=== MENU PARKING ===\n");
        printf("1. Ajouter une voiture\n");
        printf("2. Afficher voitures dans le parking\n");
        printf("3. Retirer une voiture\n");
        printf("4. Afficher la file d'attente\n");
        printf("5. Afficher les niveaux\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterVoiture(); break;
            case 2: afficherParking(); break;
            case 3: retirerVoiture(); break;
            case 4: afficherAttente(); break;
            case 5: afficherNiveaux(niveaux, 6); break;
            case 0: printf("Au revoir.\n"); break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);

    return 0;
}