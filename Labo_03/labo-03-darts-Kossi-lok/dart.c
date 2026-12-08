// À vous de jouer...

/* Rappel :
     - Pas de code commenté
     - Attention à l'indentation du code
     - Code minimaliste DRY, YAGNI, SSOT et KISS
     - Commentaires si nécessaire
     - En-tête de programme
*/


#include <string.h>
#include <stdio.h>
#include <stdlib.h> 
#include <ctype.h>
#include <stdbool.h>

//Fonction pour vérifier si les arguments sont des nombres
bool estNbr(char* tab[]){
     
     for(size_t i = 1; tab[i] != 0; i++){
        if(isdigit(*tab[i]) == 0){
    
            return false;
        }
     }
     return true;
}



int main(int argc, char* argv[]) {
    
    //Les diametres des cercles
   double zone_A = 2;
   double zone_B = 10;
   double zone_C = 20;
   double zone_D = 0;

   //Les point selon les cercles
    int point, point_A = 100 , point_B = 25, point_C = 5, point_D = 0;

    //Les cordonnées de la flechete
    double crdn_x , crdn_y;
   
   //Fonction qui permet de tester les argumentent passé en parametre
   switch (argc){
    
    case 1 : 
            if(estNbr(argv) == 0)
            {
                printf("La valeur passée n'est pas valide\n.");
             return 1;
            }else{
                printf("Nombre d'argument insuffisant!!! Veuillez entrer au moins deux arguments\n");
                return 1;
             }

    case 2 : 
            
            if(estNbr(argv) == 0){
                
                printf("La valeur passée n'est pas valide.\n");
                return 2;

            } else{

                printf("Nombre d'argument insuffisant! Veuillez entrer au moins deux!");
                return 1;
            }
    
    case 3 : if(estNbr(argv) == 0)
             {
                printf("les arguments doivent être des chiffres\n");
                return 2;
             }else{
                crdn_x = strtod(argv[1], '\0');
                crdn_y = strtod(argv[2], '\0');
                
             }
             break;

    case 4 : if(estNbr(argv) == 0)
             {
                printf("les arguments doivent être des chiffres\n");
                return 2;
             }else{
                crdn_x = strtod(argv[1], '\0');
                crdn_y = strtod(argv[2], '\0');
                point_A = strtod(argv[3], '\0');

             }
             break;

    case 5 : if(estNbr(argv) == 0)
             {
                printf("les arguments doivent être des chiffres\n");
                return 2;
             }else{
                crdn_x = strtod(argv[1], '\0');
                crdn_y = strtod(argv[2], '\0');
                point_A = strtod(argv[3], '\0');
                point_B = strtod(argv[4], '\0');
            }
            break;

    case 6 : if(estNbr(argv) == 0)
             {
                printf("les arguments doivent être des chiffres\n");
                return 2;
             }else{
                crdn_x = strtod(argv[1], '\0');
                crdn_y = strtod(argv[2], '\0');
                point_A = strtod(argv[3], '\0');
                point_B = strtod(argv[4], '\0');
                point_C = strtod(argv[5], '\0');
            }
            break;

    case 7 : if(estNbr(argv) == 0)
             {
                printf("les arguments doivent être des chiffres\n");
                return 2;
             }else{
                crdn_x = strtod(argv[1], '\0');
                crdn_y = strtod(argv[2], '\0');
                point_A = strtod(argv[3], '\0');
                point_B = strtod(argv[4], '\0');
                point_C = strtod(argv[5], '\0');
                point_D = strtod(argv[6], '\0');
            }

        break;
   }

   //Parcourt des diametres des cecles et actualisation des points

    if((crdn_x <= (zone_A/2.0) && crdn_x >= zone_D) && (crdn_y <= (zone_A/2.0) && crdn_y >= zone_D))
    {
        point = point_A;

    }else if((crdn_x <= (zone_B/2.0) && crdn_x >= zone_D) && (crdn_y <= (zone_B/2.0) && crdn_y >= zone_D))
    {
        point = point_B;

    }else if((crdn_x <= (zone_C/2.0) && crdn_x >= zone_D) && (crdn_y <= (zone_C/2.0) && crdn_y >= zone_D))
    {
        point = point_C;
    }else
    {
        point = point_D;
    }

    printf("point : %d\n", point);

    return 0;
}
