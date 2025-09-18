#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date
{
    int jour;
    int mois;
    int annee;
};

struct joueur
{
    int id_Unique;
    char nom[20];
    char prenom[20];
    int numeromaillot;
    char poste[20];
    int age;
    int buts;
    struct date dateInscription;
    char statut[20];
};

struct joueur joueurs[100];
int nombreJoueurs = 0;

int main (){
    while (1)
    {
        printf("Menu:\n");
        printf("1. Ajouter un joueur\n");
        printf("2. Afficher les joueurs\n");
        printf("3. Modifier un joueur\n");
        printf("4. Supprimer un joueur\n");
        printf("5. Rechercher un joueur\n");
        printf("6. Statistiques\n");
        printf("7. Quitter\n");
        printf("Choisissez une option: ");
        int choix;
        scanf("%d", &choix);
        switch (choix)
        {
        case 1:
            ajouterJoueur();
            break;
        case 2:
            afficherJoueurs();
            break;
        case 3:
            modifierJoueur();
            break;
        case 4:
            supprimerJoueur();
            break;
        case 5:
            rechercherJoueur();
            break;
        case 6:
            statistiques();
            break;
        case 7:
            exit(0);
            break;
        default:
            printf("Option invalide.\n");
            break;
        }
    }
    
    return 0;
}

void ajouterJoueur() {
    if (nombreJoueurs >= 100) {
        printf("Limite de joueurs atteinte.\n");
        return;
    }
    struct joueur j;
    j.id_Unique = nombreJoueurs + 1;
    getchar();
    printf("Nom: ");
    fgets(j.nom, sizeof(j.nom), stdin);
    j.nom[strcspn(j.nom, "\n")] = 0; 
    printf("Prénom: ");
    fgets(j.prenom, sizeof(j.prenom), stdin);
    j.prenom[strcspn(j.prenom, "\n")] = 0;
    printf("Numéro de maillot: ");
    scanf("%d", &j.numeromaillot);
    printf("Poste: ");
    fgets(j.poste, sizeof(j.poste), stdin);
    j.poste[strcspn(j.poste, "\n")] = 0;
    printf("Âge: ");
    scanf("%d", &j.age);
    printf("Buts marqués: ");
    scanf("%d", &j.buts);
    printf("Date d'inscription (jour mois année): ");
    scanf("%d %d %d", &j.dateInscription.jour, &j.dateInscription.mois, &j.dateInscription.annee);
    printf("Statut (titulaire/remplaçant): ");
    fgets(j.statut, sizeof(j.statut), stdin);
    j.statut[strcspn(j.statut, "\n")] = 0;    
    joueurs[nombreJoueurs++] = j;

    if (j.buts > 10) {
        printf("Alerte: Le joueur %s %s est le star de l'équipe.\n", j.prenom, j.nom);
    }
    printf("Joueur ajouté avec succès.\n");
}

void afficherJoueurs() {
    if (nombreJoueurs == 0) {
        printf("Aucun joueur à afficher.\n");
        return;
    }
    for (int i = 0; i < nombreJoueurs; i++) {
        printf("ID: %d, Nom: %s, Prénom: %s, Maillot: %d, Poste: %s, Âge: %d, Buts: %d, Date d'inscription: %02d/%02d/%04d, Statut: %s\n",
                joueurs[i].id_Unique, joueurs[i].nom, joueurs[i].prenom,
                joueurs[i].numeromaillot, joueurs[i].poste, joueurs[i].age,
                joueurs[i].buts, joueurs[i].dateInscription.jour,
                joueurs[i].dateInscription.mois, joueurs[i].dateInscription.annee,
                joueurs[i].statut);
    }
}

void modifierJoueur() {
    int id;
    printf("Entrez l'ID du joueur à modifier: ");
    scanf("%d", &id);
    for (int i = 0; i < nombreJoueurs; i++) {
        if (joueurs[i].id_Unique == id) {
            printf("Modification du joueur %s %s\n", joueurs[i].prenom, joueurs[i].nom);
            printf("poste (%s): ", joueurs[i].poste);
            getchar();
            fgets(joueurs[i].poste, sizeof(joueurs[i].poste), stdin);
            joueurs[i].poste[strcspn(joueurs[i].poste, "\n")] = 0;
            printf("age (%d): ", joueurs[i].age);
            scanf("%d", &joueurs[i].age);
            printf("buts (%d): ", joueurs[i].buts);
            scanf("%d", &joueurs[i].buts);
            return;
        }
    }
    printf("Joueur non trouvé.\n");
}

void supprimerJoueur() {
    int id;
    printf("Entrez l'ID du joueur à supprimer: ");
    scanf("%d", &id);
    for (int i = 0; i < nombreJoueurs; i++) {
        if (joueurs[i].id_Unique == id) {
            for (int j = i; j < nombreJoueurs - 1; j++) {
                joueurs[j] = joueurs[j + 1];
            }
            nombreJoueurs--;
            printf("Joueur supprimé avec succès.\n");
            return;
        }
    }
    printf("Joueur non trouvé.\n");
}

void rechercherJoueur() {
    printf("Rechercher par nom , ID , poste , tranche d'âge: ");
    printf(" 1. Nom\n");
    printf(" 2. ID\n");
    printf(" 3. Poste\n");
    printf(" 4. Tranche d'âge\n");
    int choix;
    char nom[20];
    int id = 0;
    scanf("%d", &choix);
    switch (choix)
    {
    case 1:
        printf("Entrez le nom du joueur à rechercher: ");
        getchar();
        fgets(nom, sizeof(nom), stdin);
        nom[strcspn(nom, "\n")] = 0;
        for (int i = 0; i < nombreJoueurs; i++) {
            if (strcmp(joueurs[i].nom, nom) == 0) {
                printf("Joueur trouvé: %s %s, Maillot: %d, Poste: %s, Âge: %d, Buts: %d, Statut: %s\n",
                        joueurs[i].prenom, joueurs[i].nom, joueurs[i].numeromaillot,
                        joueurs[i].poste, joueurs[i].age, joueurs[i].buts, joueurs[i].statut);
                return;
            }
        }
    printf("Joueur non trouvé.\n");
    break;

    case 2:
        printf("Entrez l'ID du joueur à rechercher: ");
        scanf("%d", &id);
        for (int i = 0; i < nombreJoueurs; i++) {
            if (joueurs[i].id_Unique == id) {
                printf("Joueur trouvé: %s %s, Maillot: %d, Poste: %s, Âge: %d, Buts: %d, Statut: %s\n",
                        joueurs[i].prenom, joueurs[i].nom, joueurs[i].numeromaillot,
                        joueurs[i].poste, joueurs[i].age, joueurs[i].buts, joueurs[i].statut);
                return;
            }
        }
        printf("Joueur non trouvé.\n");
        break;
    case 3:
        {
            char poste[20];
            printf("Entrez le poste du joueur à rechercher: ");
            getchar();
            fgets(poste, sizeof(poste), stdin);
            poste[strcspn(poste, "\n")] = 0;
            for (int i = 0; i < nombreJoueurs; i++) {
                if (strcmp(joueurs[i].poste, poste) == 0) {
                    printf("Joueur trouvé: %s %s, Maillot: %d, Poste: %s, Âge: %d, Buts: %d, Statut: %s\n",
                            joueurs[i].prenom, joueurs[i].nom, joueurs[i].numeromaillot,
                            joueurs[i].poste, joueurs[i].age, joueurs[i].buts, joueurs[i].statut);
                }
            }
            break;
        }
    case 4:
        {
            int ageMin, ageMax;
            printf("Entrez la tranche d'âge (min max): ");
            scanf("%d %d", &ageMin, &ageMax);
            for (int i = 0; i < nombreJoueurs; i++) {
                if (joueurs[i].age >= ageMin && joueurs[i].age <= ageMax) {
                    printf("Joueur trouvé: %s %s, Maillot: %d, Poste: %s, Âge: %d, Buts: %d, Statut: %s\n",
                            joueurs[i].prenom, joueurs[i].nom, joueurs[i].numeromaillot,
                            joueurs[i].poste, joueurs[i].age, joueurs[i].buts, joueurs[i].statut);
                }
            }
            break;
        }
    default:
        printf("Option invalide.\n");
        break;
    }
}

void statistiques() {
    int totalButs = 0;
    int totalAge = 0;
    int maxButsIndex = 0;
    int jeuneAgeIndex = 0;
    for (int i = 0; i < nombreJoueurs; i++) {
        totalButs += joueurs[i].buts;
        totalAge += joueurs[i].age;
        if (joueurs[i].buts > joueurs[maxButsIndex].buts) {
            maxButsIndex = i;
        }
        if (joueurs[i].age < joueurs[jeuneAgeIndex].age) {
            jeuneAgeIndex = i;
        }
        
        if (joueurs[i].buts > 10)
        {
            printf("Joueur avec plus de 10 buts: %s %s, Buts: %d\n",
                    joueurs[i].prenom, joueurs[i].nom, joueurs[i].buts);
        }
        
    }
    if (nombreJoueurs > 0) {
        printf("Total des buts marqués: %d\n", totalButs);
        printf("Âge moyen des joueurs: %.2f\n", (float)totalAge / nombreJoueurs);
        printf("Joueur avec le plus de buts: %s %s, Buts: %d\n",
                joueurs[maxButsIndex].prenom, joueurs[maxButsIndex].nom, joueurs[maxButsIndex].buts);
        printf("Joueur le plus jeune: %s %s, Âge: %d\n",
                joueurs[jeuneAgeIndex].prenom, joueurs[jeuneAgeIndex].nom, joueurs[jeuneAgeIndex].age);
    } else {
        printf("Aucun joueur dans la liste.\n");
    }
}