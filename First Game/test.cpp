#include "Vec2.h"
#include <iostream>
using namespace std;
int main(int argc, char const *argv[])
{
    Vec2 vect(4,3);
    Vec2 vect2(100,200);
    Vec2 vect3(400,500);
    // cout << vect + vect2  << endl;
    // cout << vect - vect3  << endl;
    // cout << vect * 10  << endl;
    // cout << vect / 100  << endl;
    // cout << (vect==vect2) << endl;
    // cout << (vect!=vect2) << endl;
    // cout << (vect==vect3) << endl;
    // cout << (vect!=vect3) << endl;
    // cout << vect<<endl;
    // cout << vect2<<endl;
    // cout << vect3<<endl;
    // vect+=vect;
    // cout << vect<<endl;
    // vect2-=vect2;
    // cout << vect2<<endl;
    // vect3+=vect;
    // cout << vect3<<endl;
    // vect3/=10;
    // cout << vect3<<endl;
    // vect*=2;
    // cout << vect<<endl;
    cout<<vect.length()<<endl;
    cout<<vect2.length()<<endl;
    cout<<vect3.length()<<endl;
    cout<<"distance = " << vect.dist(vect3) << endl;
    return 0;
}
