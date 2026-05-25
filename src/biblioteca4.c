#include "biblioteca.h"

long cmmdc(long a, long b)    //ajuta la reductibilitate
{
    while (b != 0)
    {
        long aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}

Fractie finala_simplificata(long long numarator, long long numitor)  //face fractiile ireductibile
{
    Fractie frac;
    if (numarator == 0 || numitor == 0)
    {
        frac.numarator = 0;
        frac.numitor = 1;
        return frac;
    }
    long long comun = cmmdc(llabs(numarator), llabs(numitor));
    frac.numarator = numarator / comun;
    frac.numitor = numitor / comun;

    if (frac.numitor < 0)
    {
        frac.numarator = -frac.numarator;
        frac.numitor = -frac.numitor;
    }
    return frac;
}

Fractie fractii_adunare(Fractie f1, Fractie f2)   //adunarea corecta de fractii
{
    Fractie rezultat;
    rezultat.numarator = f1.numarator * f2.numitor + f2.numarator * f1.numitor;
    rezultat.numitor = f1.numitor * f2.numitor;
    return finala_simplificata(rezultat.numarator, rezultat.numitor);
}

Fractie inmultire_tranzitie(Fractie probabilitate_zi_curenta, int num, int numi)   //inmulteste probab. din starea curenta cu probab de tranzitie
{
    long numarator_nou = probabilitate_zi_curenta.numarator * (long)num;  //trecerile efective 
    long numitor_nou = probabilitate_zi_curenta.numitor * (long)numi;    //total iesiri
    return finala_simplificata(numarator_nou, numitor_nou);
}

void afisare(Fractie frac, FILE *fo)
{
    if (frac.numarator == 0)
        fprintf(fo, "0");
    else if (frac.numitor == 1)
        fprintf(fo, "%lld", frac.numarator);
    else

        fprintf(fo, "%lld/%lld", frac.numarator, frac.numitor);
}

void Task4(FILE *fi, FILE *fo){
    int N, K;      //nr observatii,zile
    double delta, P_start, P_target;
    int iesire[MAX_STARE];     
    int tranzitii[MAX_STARE][MAX_STARE];   //matricea de adiacenta i->j
    Fractie probabilitate_zi_curenta[MAX_STARE];
    Fractie probabilitate_zi_urmatoare[MAX_STARE];

    fscanf(fi, "%d", &N);
    fscanf(fi, "%lf", &delta);
    fscanf(fi, "%d", &K);

    fscanf(fi, "%lf", &P_start);
    fscanf(fi, "%lf", &P_target);

    double preturi[N];             //stiva prentru preturi
    for (int i = 0; i < N; i++)
      fscanf(fi, "%lf", &preturi[i]);

    int stare[N];      //imparte axa in intervale(starile Markov)
    for (int j = 0; j < N; j++)
      stare[j] = (int)floor((preturi[j]) / (delta));

    int start_stare = (int)floor(P_start / delta);
    int target_stare = (int)floor(P_target / delta);
    
    int min_stare = stare[0], max_stare = stare[0];
    for (int i = 1; i < N; i++)
    {
      if (stare[i] < min_stare)
        min_stare = stare[i];
      if (stare[i] > max_stare)
        max_stare = stare[i];
    }

    if (start_stare < min_stare)
      min_stare = start_stare;
    if (start_stare > max_stare)
      max_stare = start_stare;
    if (target_stare < min_stare)
      min_stare = target_stare;
    if (target_stare > max_stare)
      max_stare = target_stare;

    int numar_stari = max_stare - min_stare + 1;  

    for (int i = 0; i < numar_stari; i++) 
    {
      iesire[i] = 0;
      for (int j = 0; j < numar_stari; j++)
        tranzitii[i][j] = 0;
    }

    for (int i = 0; i < N - 1; i++)
    {
      int pornire = stare[i] - min_stare;
      int oprire = stare[i + 1] - min_stare;
      tranzitii[pornire][oprire]++;
      iesire[pornire]++;
    }
    //indicii normalizati
    int index_start = start_stare - min_stare;
    int index_target = target_stare - min_stare;

    for (int i = 0; i < numar_stari; i++)     
    {
      probabilitate_zi_curenta[i].numarator = 0;
      probabilitate_zi_curenta[i].numitor = 1;
    }
  
    probabilitate_zi_curenta[index_start].numarator = 1;
    probabilitate_zi_curenta[index_start].numitor = 1;

    for (int zi = 1; zi <= K; zi++)
    {
      if (zi == 1)
      {
        afisare(probabilitate_zi_curenta[index_target], fo);
        if (zi < K)
          fprintf(fo, "\n");
        continue;
      }
      for (int i = 0; i < numar_stari; i++)
      { // resetam probabilitatea pt ziua urm
        probabilitate_zi_urmatoare[i].numarator = 0;
        probabilitate_zi_urmatoare[i].numitor = 1;
      }

      for (int i = 0; i < numar_stari; i++)
      {
        if (probabilitate_zi_curenta[i].numarator == 0)
          continue;
        if (iesire[i] == 0)
          continue;

        for (int j = 0; j < numar_stari; j++)
        {
          if (tranzitii[i][j] == 0)
            continue;
          Fractie inmultire = inmultire_tranzitie(probabilitate_zi_curenta[i], tranzitii[i][j], iesire[i]);
          probabilitate_zi_urmatoare[j] = fractii_adunare(probabilitate_zi_urmatoare[j], inmultire);
        }
      }
      for (int i = 0; i < numar_stari; i++)
        probabilitate_zi_curenta[i] = probabilitate_zi_urmatoare[i];

      afisare(probabilitate_zi_curenta[index_target], fo);
      if (zi < K)
        fprintf(fo, "\n");
    }
}