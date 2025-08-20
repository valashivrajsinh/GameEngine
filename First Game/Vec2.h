#include<iostream>
#include<SFML/System/Vector2.hpp>
class Vec2
{
    public:

        float x = 0;
        float y = 0;

        Vec2();
        Vec2(float xin, float yin);
        Vec2(const sf::Vector2i& vec);

        bool operator == (const Vec2 & rhs) const ;
        bool operator != (const Vec2 & rhs) const ;

        Vec2 operator + (const Vec2 & rhs) const ;
        Vec2 operator - (const Vec2 & rhs) const ;
        Vec2 operator / (const float val) const ;
        Vec2 operator * (const float val) const ;

        void operator += (const Vec2 & rhs);
        void operator -= (const Vec2 & rhs);
        void operator *= (const float val);
        void operator /= (const float val);

        float dist(const Vec2 & rhs) const;
        float length() const;

        friend std::ostream& operator << (std::ostream& os, const Vec2& vec);
};