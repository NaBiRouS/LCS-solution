#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>



int LCSLength(char* X, char* Y, int m, int n) {
    if(m == 0 || n == 0) return 0;
    
    if(X[m-1] == Y[n-1]){
        return 1 + LCSLength(X, Y, m-1, n-1);
    }else{
        int lcs1 = LCSLength(X, Y, m, n-1);
        int lcs2 = LCSLength(X, Y, m-1, n);
        return (lcs1 > lcs2) ? lcs1 : lcs2;
    }
}

void getLCS(char* X, char* Y, int m, int n, char* lcs, int* index) {
    if(m == 0 || n == 0) return;

    if(X[m-1] == Y[n-1]){
        getLCS(X, Y, m-1, n-1, lcs, index);
        lcs[(*index)++] = X[m-1];
    }else{
        if(LCSLength(X, Y, m, n-1) > LCSLength(X, Y, m-1, n)){
            getLCS(X, Y, m, n-1, lcs, index);
        }else{
            getLCS(X, Y, m-1, n, lcs, index);
        }
    }
}


char* findLCS(char* X, char* Y, int m, int n){
    int length = LCSLength(X, Y, m, n);
    char* lcs = (char*)malloc((length+1) * sizeof(char));
    lcs[length] = '\0';

    int index = 0;
    getLCS(X, Y, m, n, lcs, &index);
 
    return lcs;
}

double calcul_temps(char* (*function)(char*,char*,int,int), char* X, char* Y, int m, int n){
    clock_t debut, fin;
    double temps = 0;
    int i,repeat = 10;
    // char* lcs;

    for (i=0; i<repeat; i++){
        debut = clock();
        function(X, Y, m, n);
        fin = clock();
        temps += ((double)(fin-debut)) / CLOCKS_PER_SEC;
    }
    temps /= repeat;

    // printf("%s\n",lcs);
    return temps;
}


long calcul_memoire(int recursion_depth, char* str1, char* str2, int m, int n){
    long memory_usage = 0;

    // for 'length' and 'index'
    memory_usage += 2 * sizeof(int);

    // for 'lcs' string
    int length = LCSLength(str1, str2, m, n);
    memory_usage += (length + 1) * sizeof(char);

    // for each recursive call:
    // - void*: return address
    // - char*: str1 and str2
    // - int parameters: m and n
    // - 2 additional int variables (lcs1 and lcs2)
    memory_usage += recursion_depth * (sizeof(void*) + 2*sizeof(char*) + 4*sizeof(int));

    return memory_usage;
}


int creer_csv_avec_entetes(FILE **fichier, char* path, char* entetes){
    *fichier = fopen(path, "w");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return 1;
    }

    fprintf(*fichier, entetes);
    return 0;
}

void ecrire_resultats(FILE **fichier, int n, double temps_recursive, double temps_recursive2, long memoire_recursive){
    char buffer[1000];
    sprintf(buffer, "%d;%f;%f;%ld\n", n, temps_recursive, temps_recursive2, memoire_recursive);
    
    // replace '.' with ',' in the buffer
    int i;
    for (i = 0; buffer[i] != '\0'; i++) if (buffer[i] == '.') buffer[i] = ',';
    fprintf(*fichier, "%s", buffer);
}


void generate_random_string(char* str, int length) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int i;
    for (i = 0; i < length; i++) {
        str[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    str[length] = '\0';
}


int main(){
    double temps_recursive,temps_recursive2;
    long memoire_recursive;

    int data_size = 120;
    int test_data[data_size];


    FILE *fichier;
    if(creer_csv_avec_entetes(&fichier, "lcs_recursive.csv", "Taille;Temps;Temps2;Memoire\n")) return 1;

    // remplir test_data avec des tailles de chaines
    int i;
    for (i = 0; i < data_size; i++) {
        test_data[i] = (i + 1) * 1;
    }

    // boucle a travers chaque taille de chaine
    for (i = 0; i < data_size; i++){
        int n = test_data[i];
        char str1[n + 1], str2[n + 1];

        
        generate_random_string(str1, n);
        generate_random_string(str2, n);

        int len1 = strlen(str1);
        int len2 = strlen(str2);
        temps_recursive = calcul_temps(findLCS,str1,str2,len1,len2);

        int max_recursion_depth = n;
        memoire_recursive = calcul_memoire(max_recursion_depth,str1,str2,len1,len2);

        ecrire_resultats(&fichier,n,temps_recursive,temps_recursive2,memoire_recursive);

        
        printf("Progression : %d%% (%d/%d)\n", (i+1)*100 / data_size, i+1, data_size);
    }


    fclose(fichier);
    printf("Resultats enregistres dans lcs_recursive.csv\n");
    
    return 0;
}
