
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


//Verification du nombre narcissique
bool is_armstrong(int number) {
    
    int exposant = log10(number) + 1;

    int tmp = number;

    int somme = 0;

    while(number != 0){
        
        int chiffre = number % 10;

        somme = somme + (int)pow((double)chiffre, (double)exposant);

        number /= 10 ;
      }
    
    if(somme == tmp){
        return true;
      }

   return false;
}


void help(void){
    printf("Usage: armstrong [options] [number]\n\n");
    printf("Check whether or not a number is an Armstrong number.\n");
    printf("Returns 0 for yes and 1 for no.\n\n");
    printf("  --version       display version and quit\n");
    printf("  --verbose, -v   display result on stdout\n");
}

int main(int argc, char *argv[]){

//verification du nombre d'argument

   if(argc > 4 || argc <= 1){
     return 2;
   }

   int nbr_saisi;

   for(int i = 1; i < argc; i++){
      if(isdigit(argv[i])){
         int nbr_saisi = atoi(argv[i]);
      }
   }
  // printf("nombre saisie :%dn", nbr_saisi);

   bool result = is_armstrong(nbr_saisi);

   return !result;
}
