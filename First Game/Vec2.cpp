#include "Vec2.h"
#include <math.h>
#include<iostream>
Vec2::Vec2() { }

Vec2 :: Vec2(float xin, float yin): x(xin) , y(yin) { }
// Vec2 :: Vec2(const sf::Vector2i& vec) : x(vec.x),y(vec.y) {}
Vec2::Vec2(sf::Vector2<int> const& v) : x(v.x), y(v.y) { }

bool Vec2 ::operator == (const Vec2 & rhs) const 
{
    return (x == rhs.x && y == rhs.y);
}

bool Vec2 ::operator != (const Vec2 & rhs) const 
{
    return !(x == rhs.x && y == rhs.y);
}


Vec2 Vec2 ::operator + (const Vec2 & rhs) const 
{
    return {x+rhs.x,y+rhs.y};
}

Vec2 Vec2 ::operator - (const Vec2 & rhs) const 
{
    return {x-rhs.x,y-rhs.y};
}

Vec2 Vec2 ::operator / (const float val) const 
{
    if(val == 0) {
        std::cout<<"Divide By '0' Not Possible";
        exit(-1);
    }
    return {x/val , y/val};
}

Vec2 Vec2 ::operator * (const float val) const 
{
    return {x*val,y*val};
}


void Vec2 ::operator += (const Vec2 & rhs)
{
    x=x+rhs.x;
    y=y+rhs.y;
}

void Vec2 ::operator -= (const Vec2 & rhs)
{
    x=x-rhs.x;
    y=y-rhs.y;
}

void Vec2 ::operator *= (const float val)
{
    x=x*val;
    y=y*val;
}

void Vec2 ::operator /= (const float val)
{
    if(val==0){
        std::cout<<"Divide By Zero Not Possibe";
    }
    x=x/val;
    y=y/val;
}


float Vec2 ::dist(const Vec2 & rhs) const
{
    return sqrt((rhs.x-x)*(rhs.x-x)+(rhs.y-y)*(rhs.y-y));
}

float Vec2 ::length() const
{
    return sqrt(x*x+y*y);
}

std::ostream& operator<<(std::ostream& os, const Vec2& vec) {
    os << "(" << vec.x << ", " << vec.y << ")";
    return os;
}