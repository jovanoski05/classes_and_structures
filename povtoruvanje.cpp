#include <iostream>
#include <cstring>

using namespace std;

class String{
    public:
    char *a;
    String(){
        a=NULL;
    }
    String (char *b)
    {
        a=new char[strlen(b)+1];
        strcpy(a,b);
    }


    ~String(){
        delete [] a;
        a=NULL;
    }

    String operator=(String &s)
    {
        delete [] a;
        a=new char[strlen(s.a)+1];
        strcpy(a,s.a);
        return *this;
    }


};
ostream &operator<<(ostream &out,String &s)
{
    out<<s.a;
    return out;
}

istream &operator>>(istream &in, String &s)
{
    char max_zb[256];
    in>>max_zb;
    delete [] s.a;
    s.a = new char[strlen(max_zb)+1];
    strcpy(s.a, max_zb);
    return in;
}


int main()
{
    char *c = "Hello World";
    String s;
    cin>>s;
    cout<<s<<endl;
    return 0;
}