#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>


#define A 0b00
#define C 0b01
#define G 0b10
#define T 0b11

unsigned char encode_char_to_2bit(char c)
{
    switch (c)
    {
        case 'A': return (unsigned char)A;
        case 'C': return (unsigned char)C;
        case 'G': return (unsigned char)G;
        case 'T': return (unsigned char)T;
        default: return (unsigned char)0b00;
    }
}

// encoder chaque 3 characteres en 1 octet
void encode_triplet_to_byte(const char *str, int length, unsigned char *encoded_str)
{
    int i = 0, j = 0;
    
    while (i + 2 < length) // au moins 3 characteres
    {
        // encoder 3 characteres en 1 octet
        unsigned char byte = 0;
        byte |= (encode_char_to_2bit(str[i]) << 4); // premier 2 bits
        byte |= (encode_char_to_2bit(str[i + 1]) << 2); // prochain 2 bits
        byte |= encode_char_to_2bit(str[i + 2]); // dernier 2 bits
        
        
        encoded_str[j++] = byte;

        i += 3;
    }
    encoded_str[j] = '\0';
}


void generate_dna_with_mutation_and_encoding(char *str1, char *str2, int length, float mutation_rate)
{
    // vecteur pour les characteres DNA coder en 2 bits
    const unsigned char charset[] = {'A', 'C', 'G', 'T'};
    float mutation_threshold = mutation_rate * RAND_MAX;

    // generer str1
    for (int i = 0; i < length; i++)
    {
        str1[i] = charset[rand() % 4];
    }

    // copeir str1 dans str2 et appliquer des mutations pour str2
    for (int i = 0; i < length; i++)
    {
        str2[i] = str1[i];
        if (rand() < mutation_threshold)
        {
            unsigned char new_char;
            do {
                new_char = charset[rand() % 4];
            } while (new_char == str2[i]);
            str2[i] = new_char;
        }
    }
    str1[length] = '\0';
    str2[length] = '\0';
}


void print_matrix(int **dp, int m, int n)
{
    printf("Matrice DP :\n");
    for (int i = 0; i <= m; i++)
    {
        for (int j = 0; j <= n; j++)
        {
            printf("%2d ", dp[i][j]);
        }
        printf("\n");
    }
}

void longest_common_subsequence(const char *str1, const char *str2, int length)
{
    int m = length;
    int n = length;

    int *prev = (int *)calloc(n + 1, sizeof(int));
    int *curr = (int *)calloc(n + 1, sizeof(int));

    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (str1[i - 1] == str2[j - 1])
            {
                curr[j] = prev[j - 1] + 1;
            }
            else
            {
                curr[j] = (prev[j] > curr[j - 1]) ? prev[j] : curr[j - 1];
            }
        }
        
        int *temp = prev;
        prev = curr;
        curr = temp;
    }

    
    int lcs_length = prev[n];
    // printf("Longueur de la LCS : %d\n", lcs_length);

    
    free(prev);
    free(curr);
}


double temp_dexecution(void (*function)(const char *, const char *, int), const char *str1, const char *str2, int length)
{
    clock_t deb, fin;
    double temps = 0;
    int iter = 10;

    for (int i = 0; i < iter; i++)
    {
        deb = clock();
        function(str1, str2, length);
        fin = clock();
        temps += ((double)(fin - deb)) / CLOCKS_PER_SEC;
    }

    temps = temps / iter;
    return temps;
}


int creer_csv_avec_entetes(FILE **fichier, char *path, char *entetes)
{
    *fichier = fopen(path, "w");
    if (*fichier == NULL)
    {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return 1;
    }
    
    fprintf(*fichier, "%s", entetes);
    return 0;
}


void ecrire_resultats(FILE **fichier, int n, double t1, double t2)
{
    char buffer[1000];
    
    sprintf(buffer, "%d;%f;%f\n", n, t1, t2);
    
    for (int i = 0; buffer[i] != '\0'; i++)
    {
        if (buffer[i] == '.')
            buffer[i] = ',';
    }
    fprintf(*fichier, "%s", buffer);
}


int main()
{
    double t1, t2;
    int data_size = 120;
    int test_data[data_size];

    FILE *fichier;
    if (creer_csv_avec_entetes(&fichier, "resultats_plcs.csv", "Taille;LCS_time1;LCS_time2\n"))
        return 1;

    
    for (int i = 0; i < data_size; i++)
    {
        test_data[i] = (i + 1) * 60;
    }

    
    for (int i = 0; i < data_size; i++)
    {
        int n = test_data[i];
        char str1[n + 1], str2[n + 1], str3[n/3 + 1], str4[n/3 + 1];

        
        generate_dna_with_mutation_and_encoding(str1, str2, n, 0.1);


        
        t1 = temp_dexecution(longest_common_subsequence, str1, str2, n);

        encode_triplet_to_byte(str1, n, str3);
        encode_triplet_to_byte(str2, n, str4);

        t2 = temp_dexecution(longest_common_subsequence, str3, str4, n/3);

        
        ecrire_resultats(&fichier, n, t1, t2);

        printf("Progression : %d%% (%d/%d)\n", (i + 1) * 100 / data_size, i + 1, data_size);
    }

    fclose(fichier);

    printf("Resultats enregistres dans resultats_lcs.csv\n");
    return 0;
}

// commands:
// gcc -O0 -o lcs lcs_matrice.c
// start /HIGH lcs
