#ifndef PLACE_H
#define PLACE_H

#include <iostream>
#include <string>
using namespace std;

struct Place
{
    int id = -1; //unique id till 0 to v-1
    string name;
    string type; // hospital,bank,etc
    bool active; //false if unactive - will hold the key though
};

struct Edge       //one road
{
    int to;       //id of the place it leads to
    int distance; //in meters
};

struct User
{
    string username;
    string password;
    string role;        //admin or commuter
};


#endif