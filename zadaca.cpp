#include <iostream>
#include <cstring>

using namespace std;

class ITStore;
void najeftina_ponuda(ITStore prodavnici[], int broj_na_prodavnici);

class Laptop{
    private:
        char firma[100];
        float mon_in;
        bool touchscreen;
        int cena;

    public:

    Laptop()    // Default constructor
    {
        strcpy(firma, "Default");
        mon_in = 0;
        touchscreen = false;
        cena = 0;
    }

    Laptop(Laptop &l)   // Copy constructor
    {
        strcpy(firma, l.firma);
        mon_in = l.mon_in;
        touchscreen = l.touchscreen;
        cena = l.cena;
    }

    Laptop(const char* firma, float mon_in, bool touchscreen, int cena)   // Parametric constructor
    {
        strcpy(this->firma, firma);
        this->mon_in = mon_in;
        this->touchscreen = touchscreen;
        this->cena = cena;
    }

    ~Laptop(){} // Destructor

    Laptop& operator=(Laptop &l1)   // Definirame operator = za podolu vo for-ot vo ITStore
    {
        strcpy(firma, l1.firma);
        mon_in = l1.mon_in;
        touchscreen = l1.touchscreen;
        cena = l1.cena;

        return *this;
    }

    // Pokraj funkcii, mozhe friend i za klasi
    friend void najeftina_ponuda(ITStore prodavnici[], int broj_na_prodavnici);
    friend istream &operator>>(istream &in, Laptop &l);
    friend class ITStore;   // Go pravime ova za da mozheme direkno da gi dobieme private elementite vo dolnata klasa
    
    // Alternativno namesto ova, mozhe da odi se vo public
};

class ITStore{
    private:
        char ime[100];
        char lokacija[100];
        Laptop dostapni_laptopi[100];
        int elementi_vo_niza;
    public:
        ITStore()   // Default constructor
        {
            strcpy(ime, "Default store");
            strcpy(lokacija, "Default location");
            elementi_vo_niza = 0;
        }

        ITStore(ITStore &store) // Copy constructor
        {
            strcpy(ime, store.ime);
            strcpy(lokacija, store.lokacija);
            elementi_vo_niza = store.elementi_vo_niza;

            for (int i=0; i<elementi_vo_niza; i++)
            {
                dostapni_laptopi[i]=store.dostapni_laptopi[i];
            }
        }

        ITStore(const char *ime, const char *lokacija, Laptop dostapni_laptopi[], int elementi_vo_niza)   // Parametarski konstruktor
        {
            strcpy(this->ime, ime);
            strcpy(this->lokacija, lokacija);
            this->elementi_vo_niza = elementi_vo_niza;

            for (int i=0; i<this->elementi_vo_niza; i++)
            {
                this->dostapni_laptopi[i]=dostapni_laptopi[i];
            }
        }

        ITStore& operator=(ITStore &store)   // Definirame operator = za podolu vo for-ot vo funkcijata za baranje najeftini ponudi
        {
            strcpy(ime, store.ime);
            strcpy(lokacija, store.lokacija);
            elementi_vo_niza = store.elementi_vo_niza;

            for (int i=0; i<elementi_vo_niza; i++)
            {
                dostapni_laptopi[i]=store.dostapni_laptopi[i];
            }

            return *this;
        }

        void print()
        {
            cout<<ime<<" "<<lokacija<<endl;
            for (int i=0; i<elementi_vo_niza; i++)
            {
                cout<<dostapni_laptopi[i].firma<<" "<<dostapni_laptopi[i].mon_in<<" "<<dostapni_laptopi[i].cena<<endl;
            }
        }

    friend istream &operator >>(istream &in, ITStore &s);
    friend void najeftina_ponuda(ITStore prodavnici[], int broj_na_prodavnici);  // Ni treba za da dobieme pristap do private elementite
};

void najeftina_ponuda(ITStore prodavnici[], int broj_na_prodavnici)
{
    bool found = false;
    ITStore prod_so_najeftina_ponuda;
    Laptop najeftin_laptop("Def", 0, false, 10000000);

    for (int i=0; i<broj_na_prodavnici; i++)
    {
        for (int j=0; j<prodavnici[i].elementi_vo_niza; j++)
        {
            if (prodavnici[i].dostapni_laptopi[j].touchscreen && prodavnici[i].dostapni_laptopi[j].cena<najeftin_laptop.cena)
            {
                found = true;
                najeftin_laptop = prodavnici[i].dostapni_laptopi[j];
                prod_so_najeftina_ponuda = prodavnici[i];
            }
        }
    }

    if (!found)
    {
        cout<<"Nema prodavnica so najeftina ponuda spored baranjeto"<<endl;
    }else
    {
        cout<<"Najeftina ponuda ima prodavnicata:"<<endl;
        cout<<prod_so_najeftina_ponuda.ime<<" "<<prod_so_najeftina_ponuda.lokacija<<endl;
        cout<<"Najniskata cena iznesuva: "<<najeftin_laptop.cena<<endl;
    }
}

istream &operator>>(istream &in, Laptop &l)
{
    in>>l.firma>>l.mon_in>>l.touchscreen>>l.cena;
    return in;
}

istream &operator >>(istream &in, ITStore &s)
{
    in>>s.ime>>s.lokacija>>s.elementi_vo_niza;
    for (int i=0; i<s.elementi_vo_niza; i++)
    {
        in>>s.dostapni_laptopi[i];
    }
    return in;
}

int main()
{
    int n;
    cin>>n;

    ITStore prodavnici[n];
    for (int i=0; i<n; i++)
    {
        cin>>prodavnici[i];
    }

    najeftina_ponuda(prodavnici, n);

    return 0;
}