#include <iostream>

using namespace std;

struct Topka{
    float x=0, y=0, z=0;
    float radius = 1;

    void set(float x, float y, float z, float radius)
    {
        this->x = x;
        this->y = y;
        this->z = z;
        this->radius = radius;
    }

    float calc_vol()
    {
        return (4.0/3)*3.14*radius*radius*radius;
    }

    void print_addr()
    {
        cout<<this->x<<endl;
    }

    void increment_radius()
    {
        radius+=1;
    }
};

void read_radius(Topka t)
{
    cout<<t.radius<<endl;
}

int main()
{
    Topka topki[3];
    for (int i=0; i<3; i++)
    {
        float x, y, z, radius;
        cout<<"Vnesete x, y, z i radius za "<<i+1<<". topka"<<endl;
        cin>>x>>y>>z>>radius;
        topki[i].set(x, y, z, radius);
    }
    Topka t1;
    t1.set(0, 1, 3, 3);
    cout<<t1.calc_vol()<<endl;
    return 0;
}