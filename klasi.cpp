#include <iostream>

using namespace std;

class Student{
    private:
        string ime;
        int index;
    public:
        void set(string ime, int index)
        {
            this->ime = ime;
            this->index = index;
        }

        string get_ime()
        {
            return ime;
        }

        int get_index()
        {
            return index;
        }

        Student()
        {
            ime = "Default";
            index = 0;
        }

        Student(Student &s)
        {
            ime = s.ime;
            index = s.index;
        }

        Student(string ime, int index)
        {
            this->ime = ime;
            this->index = index;
        }

        ~Student(){}

        friend ostream &operator<<(ostream &out, Student s);
        friend istream &operator>>(istream &in, Student &s);
};



ostream &operator<<(ostream &out, Student s)
{
    out << s.get_ime() <<" "<<s.get_index();
    return out;
}

istream &operator>>(istream &in, Student &s)
{
    in>>s.ime>>s.index;
    return in;
}

int main()
{
    Student s1;
    cin>>s1;

    Student s2("Koce", 20);

    return 0;
}