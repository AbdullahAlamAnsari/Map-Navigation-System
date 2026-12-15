#include <iostream>
#include "Place.h"
using namespace std;

int main()
{
    Place p1 = {0, "Faisal Mosque", "mosque", true};
    cout<<p1.id<<" "<<p1.name<<" "<<p1.type<<" "<<p1.active<<endl;
}