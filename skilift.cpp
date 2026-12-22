#include <iostream>
#include <cstring>
using namespace std;

struct Skilift{
    char ime[15];
    int maks;
    bool raboti;
};
struct SkiCentar
{
    char ime[20];
    char drzava[20];
    Skilift s[20];
    int broj_na_ski_liftovi;
    SkiCentar &operator=(SkiCentar &S)
    {
        strcpy(this->ime,S.ime);
        strcpy(this->drzava,S.drzava);
        this->broj_na_ski_liftovi=S.broj_na_ski_liftovi;
        for (int i=0;i<broj_na_ski_liftovi;i++)
        {
            s[i]=S.s[i];
        }

        return *this;
    }

    int presmetan_kapacitet()
    {
        int kapacitet=0;
        for (int i=0;i<broj_na_ski_liftovi;i++)
        {
            if (s[i].raboti==1)
            {
                kapacitet+=s[i].maks;
            }
        }
        return kapacitet;
    }
};

void najgolemKapacitet(SkiCentar *sc, int n)
{
    SkiCentar pom;
    pom.broj_na_ski_liftovi=0;

    for (int i=0; i<n; i++)
    {
        if (sc[i].presmetan_kapacitet() > pom.presmetan_kapacitet() || 
            (sc[i].presmetan_kapacitet() == pom.presmetan_kapacitet() && sc[i].broj_na_ski_liftovi>pom.broj_na_ski_liftovi))
        {
            pom = sc[i];
        }
    }
}

int main(){

    // Kod od zad.

    return 0;
}