#include <iostream>
#include <vector>

using namespace std;

struct student{

    string ime;
    int index;

    struct predmet{
        string ime;
        int ocena;

        void set(string ime, int ocena)
        {
            this->ime = ime;
            this->ocena = ocena;
        }
    };

    vector<predmet> slushani_pr;

    void set(string ime, int index)
    {
        this->ime = ime;
        this->index = index;
    }

    void dodaj_predmet(string ime, int ocena)
    {
        predmet nov_pr;
        nov_pr.set(ime, ocena);
        slushani_pr.push_back(nov_pr);
    }

    void print()
    {
        cout<<"Ime: "<<ime<<", index: "<<index<<endl;
        cout<<"Slushani predmeti se:"<<endl;
        for (int i=0; i<slushani_pr.size(); i++)
        {
            cout<<slushani_pr[i].ime<<" "<<slushani_pr[i].ocena<<endl;
        }
    }

    float prosek()
    {
        float vk_oc = 0;
        for (int i=0; i<slushani_pr.size(); i++)
        {
            vk_oc += slushani_pr[i].ocena;
        }

        if (slushani_pr.size() == 0)
        {
            return 0;
        }else
        {
            return vk_oc/slushani_pr.size();
        }
    }

    student operator=(student st)
    {
        this->ime = st.ime;
        this->index = st.index;
        while (slushani_pr.size()>0)
        {
            slushani_pr.pop_back();
        }

        for (int i=0; i<st.slushani_pr.size(); i++)
        {
            slushani_pr.push_back(st.slushani_pr[i]);
        }

        return *this;
    }
};

bool operator<(student st1, student st2)
{
    return st1.prosek() < st2.prosek();
}

student operator+(const student &st1, const student &st2)
{
    student new_st = st1;
    for (int i=0; i<st2.slushani_pr.size(); i++)
    {
        new_st.slushani_pr.push_back(st2.slushani_pr[i]);
    }

    return new_st;
}

float operator-(student st1, student st2)
{
    return st1.prosek()-st2.prosek();
}

ostream &operator<<(ostream &out, student s)
{
    out<<" Ime na studentot e: "<<s.ime<<", indeks e: "<<s.index<<" i ima prosek: "<<s.prosek();;
    return out;
}

istream &operator>>(istream &in, student &s)
{
    in >> s.ime >> s.index;
    return in;
}

int main()
{
    student s1, s2;
    s2.set("Pero", 100);
    s2.dodaj_predmet("Makedonski", 2);
    s2.dodaj_predmet("Matematika", 5);

    cin>>s1;
    s1.dodaj_predmet("Makedonski", 5);
    s1.dodaj_predmet("Matematika", 5);

    //s1=s2;
    s1.print();

    cout<<(s1<s2)<<endl;

    student st3;
    st3 = s1 + s2;

    st3.print();

    cout<<st3-s1<<endl;

    cout<<st3<<endl;
    return 0;
}