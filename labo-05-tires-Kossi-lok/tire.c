/**
 * @file tire.c
 * @author LOKOKPE Kossi Didier (kossi.lokokpe@heig-vd.ch)
 * @brief : Ce labo permet de reconnaitre les info d'un pneu.
 *          Exemple : P254/145R41 45623
 *          254 : Largeur du pneu en millimètres.
 *          14 : Rapport en pour cent entre la hauteur du flanc et la largeur du pneu.
 *          41 : Diamètre de la jante en pouces.
 *          45623 : Une distance exprimée en kilomètres.
 *          Aucune des valeurs entreés ne doit être inferieur ou egale a zero (0) sauf la distance
            qui peut être omise.
 *          
            Les informations fournies peuvent être données dans n'importe quel sens. C'est-à-dire 
 *          `./tire P225/55R17 12.5` et `./tire 12.5 P225/55R17` devrait donner le même résultat.

 * @version 0.1
 * @date 2022-11-28
 * @copyright Copyright (c) 2022
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include <stdbool.h>

#ifndef M_PI
#    define M_PI 3.14159265358979323846
#endif

#define MAX(A, B) ((A) > (B) ? A : B)
#define REPEAT(A, N) { for(int i = 0; i < (N); i++) printf(A); }
#define DIGITS(A) (int)(1 + log10(A))

/**
 * @brief : Cette fonction permet de recuperer les informations du pneu
 * 
 * @param tab : Tableau de chaine de caractere
 * @param position : Position de la chaine a partir de laquelle chercher les valeurs voulues
 * @param debut : Debut de l'interval a partir duquel recuperer la dimension
 * @param fin : Debut de l'interval a partir duquel recuperer la dimension
 */
double dimension(char* tab[], size_t position, size_t debut , size_t fin){
    char* tmp[8];
    double num = atoi(strncpy(tmp, tab[position]+(debut+1) , fin));
    tmp[0] = '\0'; // pour vider le tableau
    return num ;
}

void help(){
    printf("Usage\n--version [./tire P254/145R41 45623]\n\n");
    printf("254 : Largeur du pneu en millimètres.\n 14 : Rapport en pour cent entre la hauteur du flanc et la largeur du pneu.\n"
    "41 : Diamètre de la jante en pouces.\n 45623 : Une distance exprimée en kilomètres\n\n");
    printf("P - / - R sont des caracteres de references.\n"
    "Aucune des valeurs entreés ne doit être inferieur ou egale a zero (0) sauf la distance"
    "qui peut être omise.\n\n");
}

int main(int argc, char *argv[]){//debut du programme

    //Verification du nombre d'argument
    if(argc <= 1){
        return 2;
    }
    if(argc > 3){
        return 3;
    }
    //recuperation des position des lettres comprises dans la chaine saisie
    size_t taille = 0;
    size_t position = 0; // Pour avoir la position de P
    int espace1, espace2;
    //Recherche de la position de P
    for(size_t i = 1; i < argc; ++i){
       if(strchr(argv[i], 'P') != NULL){
        position = i;
        taille = strlen(argv[position]);
       }
       //Verification de la presence de --help
       if(strcmp(argv[i], "--help") == 0){
        help();
        return 0;
       }
       //Verification de la presence de --version
       if(strcmp(argv[i], "--version") == 0){
        printf("Version 1.0.0 (c)2019 LOKOKPE Didier <kossidid.lokokpe@heig-vd.ch>\n");
        return 0;
       }
    }
    // pointeur sur un caractere pour trouver l'adresse du caractere concerné
    char *ptr;
    float distance_fourni;
    //initialisation des position des differenres lettres
    size_t p_pos = -1, r_pos = 0, slash_pos = 0;  
    if(position){
    ptr = strchr(argv[position], 'P');
    p_pos = (size_t)(ptr - argv[position]);//Position de P
    ptr = strchr(argv[position], 'R');
    r_pos= (size_t)(ptr - argv[position]);//Position de R
    ptr = strchr(argv[position], '/');
    slash_pos = (size_t)(ptr - argv[position]);//Position du /
    }
    //Verification si la distance a été fourni
    if((position == 2 && (argc - position) >= 1) || (position == 1 && (argc - position) > 1)){
        distance_fourni = atof(argv[argc - position])*pow(10,3);
    }else{
        distance_fourni = 1.; //Valeure de réféerence au cas ou la distance n'est pas fourni
    }

    //Recuperation des dimensions ou informations du pneu
    double diametre_jante = dimension(argv, position, r_pos, taille)*2.54;//conversion de pouce en cm
    double largeur_pneu = dimension(argv, position, p_pos, slash_pos)*pow(10,-1);//conversion de millimetre en cm
    double raport = dimension(argv, position, slash_pos, r_pos);
    double hauteur_pneu = (raport*largeur_pneu)/100;
    double diametre_roue = diametre_jante + hauteur_pneu*2;
    double perimetre_roue = diametre_roue*M_PI*pow(10,-2);
    double rev_km = 1/(perimetre_roue * pow(10,-3));
    double rev_totale = distance_fourni/perimetre_roue;
    //Condition en cas d'erreur de lecture des informations du pneu
   if(*argv[position] != 'P' || r_pos == 0 || slash_pos == 0 || diametre_jante <= 0 || largeur_pneu <= 0 || raport <= 0 || raport > 100){
        return 1;
    }
    //Verification du signe et de valeur de la distance
   if(distance_fourni <= 0){
    printf("La distance fournie est : %.2f la position de p est %li et argc est %i\n", distance_fourni, position, argc);
        return 4;
    }
    //Variable temporaire des dimensions
    double tmp_diametre_roue = diametre_roue, tmp_peri_roue = perimetre_roue, tmp_rev_km = rev_km, tmp_rev_tot = rev_totale;
    //Tableau des dimensions pour verifier quand faut-il remetre le nombre de chiffre a 1
    double casier[] = {tmp_diametre_roue, tmp_peri_roue, tmp_rev_km, tmp_rev_tot};
    for (size_t i = 0; i < 4; ++i)
    {
        if((int)casier[i] == 0){
            casier[i] = 1;
        }
    }
    //Recuperation du nombre chiffre constituant les dimensions
    int espace_diametre = DIGITS(casier[0]), espace_peri = DIGITS(casier[1]), espace_rev_k = DIGITS(casier[2]), espace_rev_t = DIGITS(casier[3]);
    
    size_t max = 0;
    for (size_t i = 0; i < 4; i++){
        max = MAX(max, casier[i]);
    }
    //Tableau dynamique a afficher quand la revolution est differente de zero
    if(distance_fourni != 1. && argc == 3){
        espace1 = strlen("Revolutions");//nombre de caractere de revolution
        espace2 = abs(DIGITS(max));//nombre de chiffre du nombre le plus grand
        printf("┌");REPEAT("─", espace1+2);printf("┬"); REPEAT("─", espace2+8); printf("┐\n");
        printf("│ Diametre"); REPEAT(" ",espace1-strlen("Diametre")); printf(" │ "); REPEAT(" ", espace2-espace_diametre); printf("%.2lf cm │\n",diametre_roue);
        printf("│ Perimetre"); REPEAT(" ",espace1-strlen("Perimetre")); printf(" │ "); REPEAT(" ", espace2-espace_peri); printf("%.2lf m  │\n",perimetre_roue);
        printf("│ Rev/km"); REPEAT(" ",espace1-strlen("Rev/km")); printf(" │ "); REPEAT(" ", espace2-espace_rev_k); printf("%.1lf%*c│\n",rev_km,5,' ');
        printf("├");REPEAT("─", espace1+2); printf("┼"); REPEAT("─", espace2+8); printf("┤\n");
        printf("│ Revolution"); REPEAT(" ",espace1-strlen("Revolution")); printf(" │ "); REPEAT(" ", espace2-espace_rev_t); printf("%.2lf%*c│\n",rev_totale,4,' ');
        printf("└");REPEAT("─", espace1+2); printf("┴"); REPEAT("─", espace2+8); printf("┘\n");
    }
    //Tableau a afficher quand la distance n'est pas fournie
    if(position == 1 && argc == 2){
        espace1 = strlen("Perimeter");//nombre de caractere de perimetre
        espace2 = DIGITS(max);//nombre de chiffre du nombre le plus grand
        printf("┌");REPEAT("─", espace1+2);printf("┬"); REPEAT("─", espace2+8); printf("┐\n");
        printf("│ Diametre"); REPEAT(" ",espace1-strlen("Diametre")); printf(" │ "); REPEAT(" ", espace2-espace_diametre); printf("%.2lf cm │\n",diametre_roue);
        printf("│ Perimetre"); REPEAT(" ",espace1-strlen("Perimetre")); printf(" │ "); REPEAT(" ", espace2-espace_peri); printf("%.2lf m  │\n",perimetre_roue);
        printf("│ Rev/km"); REPEAT(" ",espace1-strlen("Rev/km")); printf(" │ "); REPEAT(" ", espace2-espace_rev_k); printf("%.1lf%*c│\n",rev_km,5,' ');
        printf("└");REPEAT("─", espace1+2); printf("┴"); REPEAT("─", espace2+8); printf("┘\n");
    }
    return 0;
}//fin du programme