#include <iostream>
#include <cstring>

using namespace std;

enum tip{
    POP,
    RAP,
    ROK
};

class Pesna{
    public:
        char *ime;
        float vreme;
        tip tip_pesna;

    Pesna()
    {
        ime = NULL;
        vreme = 0;
        tip_pesna = tip::POP;
    }

    Pesna(Pesna &p)
    {
        ime = new char[strlen(p.ime) + 1];
        strcpy(ime, p.ime);
        vreme = p.vreme;
        tip_pesna = p.tip_pesna;
    }

    Pesna(char *ime, float vreme, tip tip_pesna)
    {
        this->ime = new char[strlen(ime)+1];
        strcpy(this->ime, ime);
        this->vreme = vreme;
        this->tip_pesna = tip_pesna;
    }

    void set_params(char *ime, float vreme, tip tip_pesna)
    {
        delete [] ime;
        this->ime = new char[strlen(ime)+1];
        strcpy(this->ime, ime);
        this->vreme = vreme;
        this->tip_pesna = tip_pesna;
    }

    ~Pesna()
    {
        delete [] ime;
        ime = NULL;
    }

    void pecati(){
        cout<<"\""<<ime<<"\"-"<<vreme<<"min"<<endl;
    }

    Pesna operator=(Pesna &pes)
    {
        delete [] ime;
        ime = new char[strlen(pes.ime)+1];
        strcpy(ime, pes.ime);
        vreme = pes.vreme;
        tip_pesna = pes.tip_pesna;

        return *this;
    }
};

istream &operator>>(istream &in, Pesna &p)
{
    delete [] p.ime;
    char ime_pesna[256];
    int tip_pesna;
    in>>ime_pesna>>p.vreme>>tip_pesna;

    p.ime = new char[strlen(ime_pesna)+1];
    strcpy(p.ime, ime_pesna);

    p.tip_pesna = tip(tip_pesna);

    return in;
}

class CD{
    public:
    Pesna pesni[10];
    int broj_pesni;
    float maks_vreme;

    CD()
    {
        broj_pesni = 0;
        maks_vreme = 20;
    }

    int s(int a)
    {
        return a;
    }

    CD(CD &cd)
    {
        broj_pesni = cd.broj_pesni;
        maks_vreme = cd.maks_vreme;
        for (int i=0; i<broj_pesni; i++)
        {
            pesni[i] = cd.pesni[i];
        }
    }

    CD(int broj_pesni, float maks_vreme, Pesna pesni[])
    {
        this->broj_pesni = broj_pesni;
        this->maks_vreme = maks_vreme;
        for (int i=0; i<broj_pesni; i++)
        {
            this->pesni[i]=pesni[i];
        }
    }

    ~CD()
    {

    }

    void dodadiPesna(Pesna p)
    {
        float vk_min = 0;
        for (int i=0; i<broj_pesni; i++)
        {
            vk_min+=pesni[i].vreme;
        }

        if (vk_min+p.vreme <= maks_vreme && broj_pesni+1 <= 10)
        {
            broj_pesni+=1;
            pesni[broj_pesni-1] = p;
        }else
        {
            cout<<"Ne mozhe da se dodade pesnata \""<<p.ime<<"\""<<endl;
        }
    }

    void pecatiPesniPoTip(tip t)
    {
        for (int i=0; i<broj_pesni; i++)
        {
            if (pesni[i].tip_pesna == t)
                pesni[i].pecati();
        }
    }
};

ostream &operator<<(ostream &out, CD &c)
{
    for (int i=0; i<c.broj_pesni; i++)
    {
        out<<"\""<<c.pesni[i].ime<<"\"-"<<c.pesni[i].vreme<<"min"<<endl;
    }

    return out;
}

int main()
{
    int m;
    cin>>m;
    Pesna pesni[m];
    CD c1;
    for (int i=0; i<m; i++)
    {
        cin>>pesni[i];
        c1.dodadiPesna(pesni[i]);
    }

    //c1.pecatiPesniPoTip(tip::POP);
    cout<<c1;

    return 0;
}